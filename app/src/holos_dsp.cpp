// HOLOS's sound (holos.hpp): the rack's modules running. Everything is computed in sub-blocks of 32 frames: the
// knobs as moved (macros, modulators), the SEQ's events, then the voice, its partner and the VCA a sample at a time,
// the processors in the layout, the OUT. Native effects and the SYNTH's engines run on the sub-block.
#include "holos.hpp"
#include "rhythm_feel.hpp"
#include "granola.hpp"
#include "granola_ballsy.hpp"
#include "granola_synth.h"
#include "core.hpp"
#include "native_fx.hpp"
#include <algorithm>
#include <climits>
#include "walk.h"
#include <cmath>
#include <cstring>
namespace amalthea {
constexpr float HolosTailSeconds = 20.f;   // stopped: the longest a tail may ring before it is let go
namespace {
constexpr float Sr = 44100.f;
constexpr int Sub = 32;
constexpr float Pi = 3.14159265358979f, TwoPi = 6.28318530717959f;

inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float tanhish(float x) { x = clampf(x, -3.f, 3.f); return x * (27.f + x * x) / (27.f + 9.f * x * x); }
inline float frac(float x) { return x - std::floor(x); }
inline float polyblep(float t, float dt) {
  if (dt <= 0) return 0;
  if (t < dt) { t /= dt; return t + t - t * t - 1.f; }
  if (t > 1.f - dt) { t = (t - 1.f) / dt; return t * t + t + t + 1.f; }
  return 0;
}
inline float fastsin(float ph) {   // ph in cycles
  float x = frac(ph) * TwoPi - Pi;   // -pi .. pi, sin(x + pi) = -sin(x)
  const float y = x * (1.27323954f - .405284735f * std::fabs(x));
  return -(y * (.775f + .225f * std::fabs(y)));
}
float timeOf(float v, float lo, float hi) { return lo * std::pow(hi / lo, clampf(v, 0, 1)); }
float coefFor(float seconds) { return seconds <= 0 ? 1.f : 1.f - std::exp(-1.f / (seconds * Sr)); }

struct Rng {
  uint32_t s = 1;
  float bi() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return float(int32_t(s)) * (1.f / 2147483648.f); }
  float uni() { return bi() * .5f + .5f; }
};

// A state variable filter (topology preserving): low, band, high from one input.
struct Svf {
  float ic1 = 0, ic2 = 0;
  float g = .1f, k = 1.f, a1 = 0, a2 = 0, a3 = 0;
  void set(float hz, float q) {
    g = std::tan(Pi * clampf(hz, 10.f, Sr * .45f) / Sr); k = 1.f / std::max(.5f, q);
    a1 = 1.f / (1.f + g * (g + k)); a2 = g * a1; a3 = g * a2;
  }
  void run(float x, float &lp, float &bp, float &hp) {
    const float v3 = x - ic2, v1 = a1 * ic1 + a2 * v3, v2 = ic2 + a2 * ic1 + a3 * v3;
    ic1 = 2 * v1 - ic1; ic2 = 2 * v2 - ic2;
    lp = v2; bp = v1; hp = x - k * v1 - v2;
  }
  void clear() { ic1 = ic2 = 0; }
};
struct OnePole { float z = 0; float lp(float x, float c) { return z += (x - z) * c; } };
struct Delay {
  std::vector<float> b;int w = 0;
  void make(int n) { b.assign(size_t(std::max(4, n)), 0.f); w = 0; }
  int size() const { return int(b.size()); }
  void push(float x) { b[size_t(w)] = x; if (++w >= int(b.size())) w = 0; }
  float tap(float d) const {   // d samples ago (fractional, >= 1)
    const int n = int(b.size());
    d = clampf(d, 1.f, float(n - 2));
    float r = float(w) - d;
    while (r < 0) r += float(n);
    const int i = int(r);const float f = r - float(i);
    const float a = b[size_t(i)], c = b[size_t((i + 1) % n)];
    return a + (c - a) * f;
  }
  void clear() { std::fill(b.begin(), b.end(), 0.f); }
};

// ---------------------------------------------------------------- the SEQ
struct Event { int at = -1;int note = 60;float velocity = .8f;int length = 0;bool legato = false;float share = 1; };   // share: of its loudness, what the FEEL's smooth noise leaves it

// ---------------------------------------------------------------- a voice (also the partner)
struct Voice {
  int kind = HkNone;
  Rng rng;
  float freq = 220, target = 220;   // Hz (glides to target)
  float ph = 0, ph2 = 0, ph3 = 0, prev = 0, env = 0;   // phases, the operator's feedback, its index envelope
  std::array<float, 8> sp{}, sdet{}, sdrift{};   // the swarm's voices
  float drift = 0, driftTo = 0;int driftCount = 0;
  // STRING
  Delay line;OnePole loopLp;float ap = 0;int burst = 0;float burstLevel = 0;float hardLp = 0;
  // MODAL
  struct Mode { float y1 = 0, y2 = 0, c1 = 0, c2 = 0, amp = 0; };
  std::array<Mode, 6> mode{};float exc = 0, excLp = 0;
  // RUMORE
  Svf bp;float colourLp = 0, pink = 0, howl = 0, gearPh = 0;
  // NO-INPUT
  Delay loop1, loop2;Svf f1, f2;float n1 = 0, n2 = 0;
  // ENGINE
  GranolaInstrument *engine = nullptr;
  float level = 0;
  // the drums (DRUMATIC): each hit's contours (amplitude, a slower tail, pitch, click, noise), a count since it, filters
  float dAmp = 0, dAmp2 = 0, dPitch = 0, dClick = 0, dNoise = 0, dHold = 0, dHoldR = 0, dSpark = 0;int dCount = 0, dHoldN = 0;bool dOpen = false;
  Svf ds1, ds2;
  void make(int k, uint32_t seed) {
    kind = k; rng.s = seed ? seed : 1;
    for (int i = 0; i < 8; ++i) { sp[size_t(i)] = rng.uni(); sdet[size_t(i)] = rng.bi(); }
    if (k == HkString || k == HkSnare) line.make(4096);
    if (k == HkNoInput) { loop1.make(4096); loop2.make(4096); }
  }
  void trig(float vel) {
    if (holosIsDrum(kind)) { dAmp = dAmp2 = dPitch = dClick = dNoise = 1; dCount = 0; if (kind == HkKick) ph = 0; }
    env = 1;
    if (kind == HkString) { burst = int(Sr / std::max(20.f, target)); burstLevel = vel; }
    if (kind == HkModal) exc = vel;
    if (kind == HkRumore) howl = 1;
  }
};

// ---------------------------------------------------------------- a processor (own) and its memory
struct Stage {
  int kind = HkNone;
  Rng rng;
  std::array<Svf, 2> svf{};std::array<float, 8> z{};
  std::array<OnePole, 4> lp{};
  float level = 0, ping = 0;
  std::array<Delay, 6> d{};   // COMB / TAPE: 0, 1; BODY: the six strings; DIFFUSE: four allpasses each side then two tanks (in `ad`)
  std::vector<Delay> ad;
  std::array<float, 2> hold{};int holdCount = 0;
  float tapeTime = 0, wowPh = 0, flutPh = 0, lfoPh = 0;
  std::unique_ptr<NativeFx> native;std::array<uint8_t, NativeParams> cfg{};bool cfgFresh = true;int cfgAge = 0;
  void make(int k, uint32_t seed, int nativeSub) {
    kind = k; rng.s = seed ? seed : 3;
    switch (k) {
    case HkComb: d[0].make(4096); d[1].make(4096); break;
    case HkBody: for (auto &x : d) x.make(2048); break;
    case HkTape: d[0].make(int(2.6f * Sr)); d[1].make(int(2.6f * Sr)); break;
    case HkEnsemble: d[0].make(2048); d[1].make(2048); break;
    case HkDiffuse: ad.resize(12); for (int i = 0; i < 8; ++i) ad[size_t(i)].make(4096); for (int i = 8; i < 12; ++i) ad[size_t(i)].make(8192); break;
    case HkNative: native = makeNativeFx(nativeType(nativeSub)); if (native) native->clear(); break;
    default: break;
    }
  }
};

struct Mod {
  int kind = HkNone;Rng rng;double heard = -1;   // (LINK: the last of the other row's hits it took)
  float out = 0, ph = 0, held = 0, from = 0, to = 0, env = 0;int stage = 0, count = 0, notes = 0;
  std::array<float, 16> memory{};int memAt = 0;
  float lx = .1f, ly = 0, lz = 0;   // LORENZ
  float h = 0, v = 0;               // BOUNCE
  long long cycle = LLONG_MIN;      // DRUMATIC: the clock's cycle an UNCERTAIN last stepped in
  float follow = 0;
};
} // namespace

struct HolosRack::Impl {
  HolosPatch built;int root = 0, scale = 0;uint64_t serial = 0;
  HolosView view;
  std::shared_ptr<GranolaInstrument> engine;
  std::vector<GranolaNote> line;int lineTicks = 0;
  std::array<int, 12> steps{};int stepCount = 7;   // the key's semitones
  Voice voice, partner;
  Delay phase;Svf crossSvf;
  // VCA
  float vcaEnv = 0;int vcaStage = 0;float vcaVel = 1, share = 1, shareTo = 1, colourL = 0, colourR = 0, gateLeft = 0;bool gate = false;
  std::array<Stage, 3> stage{};
  std::array<Mod, HolosMods> mod{};
  // SEQ
  double clock = 0;int stepAt = 0, tickAt = -1, lineAt = 0;int lastDegree = 0, noteNow = -1;
  std::array<int8_t, 16> reg{};   // TURING's register / EUCLID's pattern
  int walk = 0;Rng seqRng;int bar = 0, barCount = 0;
  bool restored = false;   // a snapshot's memory was just given back (a start keeps its walk)
  float droneLeft = 0;
  bool wasRunning = false;
  // OUT
  float trim = 1, ms = 0, lowTone = 0, highMs = 0;uint32_t trimSerial = ~0u;int fast = 0;float tilt = 0;std::array<float, 2> dc{}, dcIn{};
  std::array<float, Sub * 2> loopBuf{};
  std::array<float, Sub * 2> spare{};int spareN = 0;double nextFrame = -1;   // what a sub-block made beyond the end of a host's block: the next one begins with it
  // Stopped, the SEQ and the voice let go and every tail (the processors' echoes, springs, rooms, the VCA's release)
  // rings out as it would; the rack falls quiet once it is silent. A tail that never dies (a loop singing on its own)
  // is let go after HolosTailSeconds, over two seconds.
  float fadeIn = 0, stopFade = 1;
  float stoppedFor = 0, quietFor = 0;bool tailDone = true;
  int scopeAt = 0, scopeDec = 0;
  Rng rng;
  // the knobs as moved, 0 .. 1
  std::array<std::array<float, HolosValues>, HolosUnits> k{};
  int notesPlayed = 0;
  size_t bytes = 0;
  // DRUMATIC: the render's context (the shared clock, the other rows), the hits waiting (ratchets, echoes), a PATTERN's
  // steps (made from its seed, its STYLE and LENGTH), what this row tells the others
  const HolosCtx *ctxNow = nullptr;float syncBpm = 0, drumBase = 110;
  AmaltheaWalk stepWalk{};int walkDirection = -1, walkAt = 0;   // a PATTERN's walk over its steps (DIRECTION)
  struct Pending { double at;float velocity;int note, length;float share = 1; };
  std::array<Pending, 24> pending{};int pendingN = 0;
  std::array<float, HolosPatternMax> weight{}, accentW{};uint32_t weightSeed = 0;int weightStyle = -1, weightLen = 0, weightBeat = 0;
  FeelTurns turns;   // COMPLEXITY's turn this bar
  long long lastStep = LLONG_MIN;double lastHeard = -1, lastStepLen = 0;int followCount = 0;
  // the last step's number, kept on the clock when the step's length changes (a SHUFFLE's source, HALF or DOUBLE)
  void restep(double stepLen) {
    if (lastStep != LLONG_MIN && lastStepLen > 0 && stepLen != lastStepLen) lastStep = (long long)std::floor(double(lastStep) * lastStepLen / stepLen + 1e-6);
    lastStepLen = stepLen;
  }
  std::array<double, 8> recentHits{};int recentAt = 0;
  HolosRowSignal sig;

  float val(int u, int p) const { return k[size_t(u)][size_t(p)]; }
  int stepped(int u, int p) const { const int s = holosParamSteps(built.unit[size_t(u)], p); return std::clamp(int(std::lround(k[size_t(u)][size_t(p)] * std::max(1, s - 1))), 0, std::max(0, s - 1)); }
  float bpm() const { return syncBpm > 0 ? syncBpm : 30.f + 170.f * val(HuSeq, 0); }
  uint32_t patternSeed = 0;   // the live patch's: a PATTERN's new rhythm (X held) needs no new rack, so the one it was made with is no guide
  bool drumSeq() const { return built.unit[HuSeq].kind == HkPattern || built.unit[HuSeq].kind == HkFollow; }
  float voiceHz() const { return holosIsDrum(voice.kind) ? drumBase * voice.freq : voice.freq; }

  // ---- a PATTERN's steps (holosDrumWeights, holos.cpp)
  void drumWeights(uint32_t seed, int style, int len, int beat) {
    weightSeed = seed; weightStyle = style; weightLen = len; weightBeat = beat;
    holosDrumWeights(seed, style, len, weight.data(), accentW.data(), beat);
  }
  // ---- DRUMATIC's SEQ on the shared clock: this sub-block's events (p0: the transport's frame at its start)
  int eventsSynced(Event *ev, double p0) {
    int n = 0;
    const double p1 = p0 + Sub;
    auto emit = [&](int at, int note, float vel, int length, float share = 1) { if (n < 8) ev[n++] = Event{std::clamp(at, 0, Sub - 1), note, clampf(vel, .1f, 1.f), std::max(32, length), false, share}; };
    for (int i = 0; i < pendingN;) {   // ratchets and echoes come due
      const auto &q = pending[size_t(i)];
      if (q.at < p1) { if (q.at >= p0 - Sub * 8) emit(int(q.at - p0), q.note, q.velocity, q.length, q.share); pending[size_t(i)] = pending[size_t(--pendingN)]; }
      else ++i;
    }
    const auto &own = built.unit[HuSeq];
    const double sixteenth = 60.0 / double(syncBpm) / 4.0 * Sr;
    // SHUFFLE: another row's PATTERN (its knobs as set), played here on this row's sound and note
    const HolosModule *from = ctxNow && ctxNow->seqFrom && ctxNow->seqFrom->kind == HkPattern ? ctxNow->seqFrom : nullptr;
    const auto &s = from ? *from : own;
    auto sv = [&](int p) { if (!from) return val(HuSeq, p); const int st = holosParamSteps(*from, p); return st > 1 ? from->v[size_t(p)] / float(st - 1) : from->v[size_t(p)] / float(HolosPMax); };
    auto ss = [&](int p) { if (!from) return stepped(HuSeq, p); const int st = holosParamSteps(*from, p); return std::clamp(int(from->v[size_t(p)]), 0, std::max(0, st - 1)); };
    if (s.kind == HkPattern) {
      const uint32_t seed = from ? s.seed : patternSeed;
      const int division = ss(0);
      const double stepLen = sixteenth * holosDivisionSteps(division);
      restep(stepLen);
      const int len = std::clamp(3 + ss(1), 3, HolosPatternMax), style = ss(2), rot = ss(7);
      const int beat = holosPatternBeat(division);
      if (weightSeed != seed || weightStyle != style || weightLen != len || weightBeat != beat) drumWeights(seed, style, len, beat);
      const float density = sv(3), accent = sv(4), ratchet = sv(5), chaos = sv(6), gate = sv(9);
      const int note = degreeNote(stepped(HuSeq, 8), 0);   // (its own note: a FOLLOW's is at the same place)
      const double swing = (division == 1 || division == 3) && ctxNow ? clampf(ctxNow->swing, 0, .9f) * .5 * stepLen : 0;
      if (lastStep != LLONG_MIN && double(lastStep) * stepLen > p1 + stepLen) lastStep = LLONG_MIN;   // (the transport went back)
      const int direction = from ? 0 : ctxNow ? std::clamp(ctxNow->direction, 0, 18) : 0;
      if (lastStep == LLONG_MIN || direction != walkDirection) { amalthea_walk_start(&stepWalk, seed ^ 0x51ed27u); walkDirection = direction; }
      for (long long st = (long long)std::floor((p0 - swing) / stepLen) - 1; double(st) * stepLen < p1; ++st) {
        const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
        if (t < p0 || t >= p1 || st <= lastStep) continue;
        lastStep = st;
        // FORWARD follows the transport (a row started late joins in place); the others walk from where it started
        const int i = direction == 0 ? int(((st + rot) % len + len) % len) : (std::clamp(amalthea_walk_next(&stepWalk, direction, len), 0, len - 1) + rot) % len;
        walkAt = i;
        // COMPLEXITY (CHAOS): now and then a bar plays up (rhythm_feel.hpp); RATCHET 0: never a repeat
        long long play[2];double later[2];
        const int plays = turns.map(st, len, chaos, play, later);
        for (int c = 0; c < plays; ++c) {
          const int j = direction == 0 ? int(((play[c] + rot) % len + len) % len) : int(((i + (play[c] - st)) % len + len) % len);
          const double tj = t + later[c] * stepLen;
          bool hit = turns.flip(weight[size_t(j)] >= 1.f - density, chaos, 0);
          const bool fill = !c && turns.fill(st, len, j, chaos);
          if (!hit && !fill) continue;
          const float vel = accentW[size_t(j)] >= 1.f - accent ? 1.f : .5f + .25f * seqRng.uni(), share = swellHit(seed, tj / stepLen, vel, ctxNow ? ctxNow->swell : 0.f) / vel;
          const int length = int(stepLen * (turns.rushing(st) ? .5 : 1.) * (.05 + .93 * gate));
          if (tj < p1) emit(int(tj - p0), note, vel, length, share);
          else if (pendingN < 24) pending[size_t(pendingN++)] = {tj, vel, note, std::max(32, length), share};
          const int rat = turns.repeats(ratchet, fill);
          for (int k = 1; k < rat && pendingN < 24; ++k) pending[size_t(pendingN++)] = {tj + k * stepLen / rat, vel * std::pow(.8f, float(k)), note, std::max(32, int(stepLen / rat * (.05 + .9 * gate))), share};
        }
      }
      view.drumLength = len;
      for (int q = 0; q < len; ++q) view.drum[size_t(q)] = int8_t(weight[size_t(q)] >= 1.f - density ? (accentW[size_t(q)] >= 1.f - accent ? 2 : 1) : 0);
      view.drumStep = direction == 0 ? int((((long long)std::floor(p1 / stepLen) + rot) % len + len) % len) : walkAt;
    } else if (s.kind == HkFollow) {
      const int src = stepped(HuSeq, 0), delay = stepped(HuSeq, 1), every = 1 + stepped(HuSeq, 4), mode = stepped(HuSeq, 5);
      const double stepLen = sixteenth * holosDivisionSteps(stepped(HuSeq, 2));
      restep(stepLen);
      const float chance = val(HuSeq, 3), accent = val(HuSeq, 6), gate = val(HuSeq, 7);
      const int note = degreeNote(stepped(HuSeq, 8), 0), length = int(stepLen * (.05 + .93 * gate));
      view.drumLength = 0;
      const HolosRowSignal *sg = ctxNow && ctxNow->rows && src != ctxNow->self && src >= 0 && src < HolosRowsMax ? &ctxNow->rows[src] : nullptr;
      if (sg) for (int h = 0; h < sg->hits; ++h) {
        const double a = sg->at[size_t(h)];
        if (a <= lastHeard) continue;
        lastHeard = a; recentHits[size_t(recentAt++ & 7)] = a;
        if (mode != 0) continue;
        if (++followCount % every) continue;   // ECHO: the other row's hits, DELAY steps later
        if (seqRng.uni() >= chance) continue;
        const double t = a + delay * stepLen;
        const float vel = sg->velocity[size_t(h)] * (seqRng.uni() < accent ? 1.f : .7f);
        if (t < p1) emit(int(t - p0), note, vel, length);
        else if (pendingN < 24) pending[size_t(pendingN++)] = {t, vel, note, length};
      }
      if (mode == 1) {   // INVERT: on the division's steps where the other row is quiet
        if (lastStep != LLONG_MIN && double(lastStep) * stepLen > p1 + stepLen) lastStep = LLONG_MIN;
        for (long long st = (long long)std::floor(p0 / stepLen); double(st) * stepLen < p1; ++st) {
          const double t = double(st) * stepLen;
          if (t < p0 || st <= lastStep) continue;
          lastStep = st;
          bool near = false;for (double a : recentHits) near |= std::fabs(a - t) < stepLen * .5;
          if (near || ++followCount % every || seqRng.uni() >= chance) continue;
          emit(int(t - p0), note, seqRng.uni() < accent ? .9f : .6f, length);
        }
      }
    }
    std::sort(ev, ev + n, [](const Event &a, const Event &b) { return a.at < b.at; });
    return n;
  }
  // ---- a drum's filters, for this sub-block
  void prepDrum(Voice &v, const std::array<float, HolosValues> &q) {
    const float base = drumBase * v.freq;
    switch (v.kind) {
    case HkSnare: v.ds1.set(700.f * std::pow(2.f, q[5] * 3.5f), 1.1f); break;
    case HkHats: { const float hz = std::min(3200.f * std::pow(2.f, q[2] * 1.8f), 16000.f); v.ds1.set(hz, .8f + q[3] * 7.f); v.ds2.set(std::min(hz * (1.f + q[7] * .18f), 16500.f), .8f + q[3] * 7.f); break; }
    case HkClang: v.ds1.set(std::min(base * 3.f, 12000.f), 2.f); break;
    case HkBurst: { const int mode = std::clamp(int(std::lround(q[1] * 4)), 0, 4);
      const float hz = clampf((mode == 4 ? base * 4.f : base) * std::pow(2.f, (q[4] - .5f) * 2.f * v.dPitch * 4.f), 30.f, 16000.f);
      v.ds1.set(hz, .6f + q[3] * q[3] * 16.f); v.ds2.set(std::min(hz * 1.09f, 16500.f), .6f + q[3] * q[3] * 16.f); break; }
    case HkClap: v.ds1.set(base, 1.4f + q[4] * 3.f); v.ds2.set(base * 1.12f, 1.4f + q[4] * 3.f); break;
    default: break;
    }
  }
  int degreeNote(int degree, int octaveOffset) const {
    const int n = std::max(1, stepCount);
    const int o = degree >= 0 ? degree / n : -((-degree + n - 1) / n);
    const int i = degree - o * n;
    return 48 + root + 12 * (o + octaveOffset) + steps[size_t(i)];
  }

  // ---- the knobs: the live patch's values (where its structure is this rack's), the macros, the modulators
  void knobs(const HolosPatch &live, const HolosCtx &c) {
    const bool same = holosSameStructure(live, built);
    const HolosPatch &src = same ? live : built;
    for (int u = 0; u < HolosUnits; ++u) {
      const auto &m = src.unit[size_t(u)];
      for (int p = 0; p < HolosValues; ++p) {
        const int st = holosParamSteps(m, p);
        k[size_t(u)][size_t(p)] = st > 1 ? m.v[size_t(p)] / float(st - 1) : m.v[size_t(p)] / float(HolosPMax);
      }
    }
    for (int i = 0; i < HolosMacros; ++i) {
      const auto &r = src.macro[size_t(i)];
      view.macro[size_t(i)] = c.macro[size_t(i)];
      if (r.unit < 0 || r.unit >= HolosUnits || !c.macro[size_t(i)]) continue;
      auto &x = k[size_t(r.unit)][size_t(r.param)];
      // the macro's whole window each way for a full offset (GRANOLA's route of 100 is half), never less than a third of
      // the knob's travel: what an LFO moves through the MOD MATRIX is seen and heard to move
      const float span = float(r.hi - r.lo) / float(HolosPMax), reach = std::copysign(std::max(std::fabs(span), .35f), span == 0 ? 1.f : span);
      x = clampf(x + c.macro[size_t(i)] * reach * 2.f, 0, 1);
    }
    for (int i = 0; i < HolosMods; ++i) {
      const auto &m = src.unit[size_t(HuMod1 + i)];
      if (m.kind == HkNone) continue;
      const int t = m.v[HolosTargetParam], u = t / 16, p = t % 16;
      if (u < 0 || u >= HolosUnits || p >= HolosValues) continue;
      const float depth = (m.v[10] - 500) / 500.f;
      auto &x = k[size_t(u)][size_t(p)];
      x = clampf(x + mod[size_t(i)].out * depth * .5f, 0, 1);
    }
    view.knob = k;
  }

  // ---- the SEQ: this sub-block's events
  int events(Event *ev, bool start) {
    const auto &s = built.unit[HuSeq];
    int n = 0;
    const int oct = stepped(HuSeq, 1) - 2;
    const float stepLen = 60.f / bpm() / 4.f * Sr;   // a sixteenth
    const float gateK = .05f + .95f * val(HuSeq, 2);
    auto emit = [&](int at, int note, float vel, int length, bool legato = false) {
      if (n < 8) ev[n++] = Event{at, note, clampf(vel, .1f, 1.f), std::max(16, length), legato};
    };
    auto hits = [&](int count, int pulses, int rotate, int step) {
      if (pulses <= 0) return false;
      const int i = ((step + rotate) % count + count) % count;
      return (i * pulses) % count < pulses;
    };
    if (start) { clock = 0; stepAt = -1; tickAt = -1; lineAt = 0; bar = 0; droneLeft = 0; if (!restored) walk = 0; }
    restored = false;
    switch (s.kind) {
    case HkDrone: {
      if (start) { lastDegree = stepped(HuSeq, 4); emit(0, degreeNote(lastDegree, oct), .85f, 1 << 30); }
      const float barLen = stepLen * 16;
      const float change = val(HuSeq, 5);
      const double before = clock;clock += Sub;
      if (int(clock / barLen) != int(before / barLen)) {
        ++bar;
        const int every = change < .05f ? 0 : std::max(1, int(16 * std::pow(1 - change, 2.f)) + 1);
        if (every && bar % every == 0) {
          const int span = 1 + int(val(HuSeq, 6) * 6);
          lastDegree = stepped(HuSeq, 4) + int(seqRng.uni() * float(span * 2 + 1)) - span;
          const bool re = seqRng.uni() < val(HuSeq, 7);
          emit(0, degreeNote(lastDegree, oct), .8f, 1 << 30, !re);
        } else if (seqRng.uni() < val(HuSeq, 7) * .5f) emit(0, degreeNote(lastDegree, oct), .7f, 1 << 30);
      }
      break;
    }
    case HkLine: {
      if (line.empty() || lineTicks <= 0) break;
      const float tickLen = 60.f / bpm() / 24.f * Sr;
      for (int f = 0; f < Sub; ++f) {
        const int tick = int(clock / tickLen) % lineTicks;
        clock += 1;
        if (tick == tickAt) continue;
        tickAt = tick;
        for (const auto &nt : line) {
          if (nt.tick != tick) continue;
          if (seqRng.uni() < val(HuSeq, 4) * .7f) continue;
          const float acc = val(HuSeq, 5);
          const float vel = (nt.velocity / 127.f) * (1 - acc * .5f) + acc * .5f * (seqRng.uni() < .3f ? 1.f : .4f);
          emit(f, 48 + root + 12 * oct + nt.semitones, vel, int(nt.duration * tickLen * gateK * 1.6f));
        }
      }
      break;
    }
    default: {   // the stepped ones: one decision a sixteenth
      for (int f = 0; f < Sub; ++f) {
        const int step = int(clock / stepLen);
        clock += 1;
        if (step == stepAt) continue;
        stepAt = step;
        const int len = int(stepLen * gateK);
        if (s.kind == HkTuring) {
          const int length = 2 + stepped(HuSeq, 4);
          const int i = step % length;
          const int range = 1 + int(val(HuSeq, 6) * 13);
          if (seqRng.uni() < val(HuSeq, 5) * .5f || reg[size_t(i)] < 0) reg[size_t(i)] = int8_t(int(seqRng.uni() * float(range)));
          view.patternLength = length;
          for (int q = 0; q < length; ++q) view.pattern[size_t(q)] = reg[size_t(q)];
          view.step = i;
          if (seqRng.uni() < val(HuSeq, 7)) emit(f, degreeNote(reg[size_t(i)], oct), .6f + .4f * seqRng.uni(), len);
        } else if (s.kind == HkEuclid) {
          const int count = 3 + stepped(HuSeq, 4);
          const int pulses = std::max(1, int(std::lround(val(HuSeq, 5) * count)));
          const int rotate = stepped(HuSeq, 6);
          const int i = step % count;
          view.patternLength = count;
          for (int q = 0; q < count; ++q) view.pattern[size_t(q)] = hits(count, pulses, rotate, q) ? int8_t(0) : int8_t(-1);
          view.step = i;
          if (hits(count, pulses, rotate, i)) {
            if (seqRng.uni() < val(HuSeq, 7)) walk = std::clamp(walk + (seqRng.uni() < .5f ? -1 : 1) * (1 + int(seqRng.uni() * 2)), -2, 9);
            const bool accent = (i % 4 == 0) && seqRng.uni() < .5f + val(HuSeq, 8) * .5f;
            emit(f, degreeNote(walk, oct), accent ? 1.f : .55f + (1 - val(HuSeq, 8)) * .3f, len);
          }
        } else {   // CHANCE
          view.patternLength = 0;
          if (seqRng.uni() < val(HuSeq, 4)) {
            const int range = 1 + int(val(HuSeq, 5) * 12);
            if (seqRng.uni() >= val(HuSeq, 6)) lastDegree = int(seqRng.uni() * float(range * 2 + 1)) - range / 2;
            const float acc = val(HuSeq, 7);
            emit(f, degreeNote(lastDegree, oct), seqRng.uni() < acc * .5f ? 1.f : .5f + .3f * seqRng.uni(), int(len * (.5f + seqRng.uni())));
          }
        }
      }
      break;
    }
    }
    return n;
  }

  // ---- the voices (a sample)
  float voiceSample(Voice &v, const std::array<float, HolosValues> &q, bool partner, float &right) {
    const float f = v.freq;
    float y = 0;right = 0;bool stereo = false;
    const float dt = f / Sr;
    // a slow wander (DRIFT, ANIMATE)
    if (--v.driftCount <= 0) { v.driftCount = 2205; v.driftTo = v.rng.bi(); }
    v.drift += (v.driftTo - v.drift) * .0005f;
    switch (v.kind) {
    case HkComplex: {
      static const float ratios[9] = {.5f, 1, 1.5f, 2, 3, 3.5f, 4, 5, 7};
      const float ratio = ratios[std::clamp(int(std::lround(q[3] * 8)), 0, 8)];
      const float df = dt * (1 + v.drift * q[7] * .012f);
      v.ph2 = frac(v.ph2 + df * ratio);
      const float m = fastsin(v.ph2);
      v.ph = frac(v.ph + df);
      const float idx = q[2] * q[2] * 2.5f;
      const float p = frac(v.ph + idx * m * .25f + 1.f);
      const float w = q[1] * 3.f;   // sine .. triangle .. saw .. square
      const float sine = fastsin(p);
      const float tri = 1.f - 4.f * std::fabs(p - .5f);
      const float saw = 2.f * p - 1.f - polyblep(p, df);
      float sq = (p < .5f ? 1.f : -1.f) + polyblep(p, df) - polyblep(frac(p + .5f), df);
      float core;
      if (w < 1) core = sine + (tri - sine) * w;
      else if (w < 2) core = tri + (saw - tri) * (w - 1);
      else core = saw + (sq - saw) * (w - 2);
      const float fold = q[4], sym = (q[5] - .5f) * 2.f;
      float x = core * (1.f + fold * 5.f) + sym * fold;
      const int type = std::clamp(int(std::lround(q[6] * 2)), 0, 2);
      if (type == 0) x = fastsin(x * .25f);
      else if (type == 1) { x = frac((x + 1.f) * .25f); x = 4.f * std::fabs(x - .5f) - 1.f; }
      else x = .55f * fastsin(x * .27f) + .3f * fastsin(x * .61f + .1f) + .15f * tanhish(x * 1.7f);
      y = x * .8f;
      break;
    }
    case HkOperator: {
      static const float ratios[10] = {.5f, 1, 1.41f, 2, 2.76f, 3, 3.5f, 4, 5.19f, 7};
      const float ratio = ratios[std::clamp(int(std::lround(q[1] * 9)), 0, 9)] + q[5] * .5f;
      v.env *= 1.f - coefFor(timeOf(q[4], .02f, 4.f));
      const float idx = q[2] * q[2] * 6.f * (.3f + .7f * v.env);
      v.ph3 = frac(v.ph3 + dt * ratio * 2.f);
      v.ph2 = frac(v.ph2 + dt * ratio);
      const float m = fastsin(v.ph2 + q[6] * q[6] * .6f * fastsin(v.ph3) + q[3] * q[3] * .45f * v.prev);
      v.prev = m;
      v.ph = frac(v.ph + dt);
      y = fastsin(v.ph + idx * m * .16f) * .8f;
      break;
    }
    case HkSwarm: {
      const int wave = std::clamp(int(std::lround(q[1] * 2)), 0, 2), n = 2 + std::clamp(int(std::lround(q[4] * 5)), 0, 5);
      const float spread = q[2] * q[2] * .04f, anim = q[3];
      float l = 0, r = 0;
      for (int i = 0; i < n; ++i) {
        auto &d = v.sdrift[size_t(i)];
        if ((v.driftCount + i * 300) % 2205 == 0) d = v.rng.bi();
        v.sdet[size_t(i)] += (d - v.sdet[size_t(i)]) * .00008f * (.2f + anim * 3.f);
        const float det = 1.f + spread * ((n > 1 ? (i / float(n - 1)) * 2.f - 1.f : 0.f) + v.sdet[size_t(i)] * anim * .7f);
        const float idt = dt * det;
        auto &p = v.sp[size_t(i)];p = frac(p + idt);
        float s;
        if (wave == 0) s = 2.f * p - 1.f - polyblep(p, idt);
        else if (wave == 1) { const float pw = .5f + (q[6] - .5f) * .8f * fastsin(v.ph2 * (1 + i * .13f)); s = (p < pw ? 1.f : -1.f) + polyblep(p, idt) - polyblep(frac(p + 1.f - pw), idt); }
        else s = 1.f - 4.f * std::fabs(p - .5f);
        const float pan = n > 1 ? (i / float(n - 1) - .5f) * q[6] : 0.f;
        l += s * (.5f - pan); r += s * (.5f + pan);
      }
      v.ph2 = frac(v.ph2 + .4f / Sr);
      const float norm = 1.4f / std::sqrt(float(n)), noise = v.rng.bi() * q[5] * q[5] * .6f;
      y = l * norm + noise; right = r * norm + noise; stereo = true;
      break;
    }
    case HkString: {
      const float period = Sr / std::max(20.f, f);
      float e = 0;
      if (v.burst > 0) { --v.burst; const float n = v.rng.bi(); v.hardLp += (n - v.hardLp) * (.2f + q[2] * .7f); e = v.hardLp * v.burstLevel; }
      e += v.rng.bi() * q[3] * q[3] * .05f * (vcaEnv + .05f);
      // the pluck's position: a comb on the excitation
      const float ex = e - v.excLp * .8f * q[4];v.excLp += (e - v.excLp) * .3f;
      const float fb = .9f + .0997f * (1.f - std::pow(q[1], .5f) * .9f);
      float x = v.line.tap(period - .5f);
      x = v.loopLp.lp(x, .15f + q[2] * .85f);
      const float a = q[5] * .6f;   // STRETCH: an allpass in the loop
      const float apo = -a * x + v.ap;v.ap = x + a * apo;
      v.line.push(clampf(apo * fb + ex, -2.f, 2.f));
      y = apo * 1.2f;
      break;
    }
    case HkModal: {
      if (v.exc > 0) { v.excLp += (v.exc - v.excLp) * (.05f + q[6] * .9f); v.exc *= .6f; if (v.exc < .001f) v.exc = 0; }
      else v.excLp *= .7f;
      const float in = v.excLp;
      float s = 0;
      for (auto &m : v.mode) { const float o = m.c1 * m.y1 - m.c2 * m.y2 + in * m.amp; m.y2 = m.y1; m.y1 = o; s += o; }
      y = s * .25f;
      break;
    }
    case HkRumore: {
      const float white = v.rng.bi();
      v.pink = v.pink * .97f + white * .03f;
      const float c = q[1];
      float n = white * c + v.pink * 6.f * (1.f - c);
      if (v.rng.uni() < q[3] * q[3] * .01f) n += v.rng.bi() * 12.f;
      v.howl *= .99995f;
      const float hz = f * (1.f + q[5] * (v.howl * 1.5f + .08f * fastsin(v.ph2)));
      v.ph2 = frac(v.ph2 + 3.f / Sr);
      v.bp.set(hz, 1.f + q[2] * q[2] * 80.f);
      float lp, bp, hp;v.bp.run(n, lp, bp, hp);
      v.gearPh = frac(v.gearPh + (4.f + q[4] * 60.f) / Sr);
      const float gear = 1.f - q[4] * (v.gearPh < .3f ? 0.f : .85f);
      y = tanhish(bp * (1.f + q[2] * 3.f) * (1.f + q[6] * 6.f)) * gear * .7f;
      break;
    }
    case HkNoInput: {
      const float period = Sr / std::max(20.f, f);
      const float drift = 1.f + v.drift * q[6] * .3f;
      v.f1.set(f * std::pow(2.f, (q[2] - .5f) * 4.f) * drift, 1.f + q[3] * 14.f);
      v.f2.set(f * 1.5f * std::pow(2.f, (q[2] - .5f) * 4.f) / drift, 1.f + q[3] * 10.f);
      float l1, b1, h1, l2, b2, h2;
      const float x1 = v.loop1.tap(period), x2 = v.loop2.tap(period / 1.5f);
      v.f1.run(x1 + x2 * q[5] * .6f, l1, b1, h1);
      v.f2.run(x2 + x1 * q[5] * .6f, l2, b2, h2);
      const float g = 1.f + q[1] * 3.f, lim = .3f + q[4] * 1.2f;
      const float y1 = tanhish(b1 * g / lim) * lim, y2 = tanhish(b2 * g / lim) * lim;
      v.loop1.push(y1 + v.rng.bi() * 1e-4f);
      v.loop2.push(y2 + v.rng.bi() * 1e-4f);
      y = (y1 + y2 * .6f) * .8f;
      right = (y1 * .6f + y2) * .8f; stereo = true;
      break;
    }
    // ---- the drums (DRUMATIC): each struck by its hit, its own contours; TUNE (and the SEQ's PITCH) its base
    case HkKick: {
      const float base = drumBase * v.freq;
      v.dPitch *= 1.f - coefFor(timeOf(1.f - q[1], .005f, .09f));            // PUNCH: how fast the pitch falls
      const float hz = base * std::pow(2.f, v.dPitch * q[2] * 4.f);             // SWEEP: from up to four octaves above
      v.ph = frac(v.ph + hz / Sr);
      const float body = 1.f + q[6] * 3.f;
      const float x = tanhish(fastsin(v.ph) * body) / tanhish(body);
      const float decay = timeOf(q[3], .06f, 2.2f);
      v.dAmp *= 1.f - coefFor(decay); v.dAmp2 *= 1.f - coefFor(decay * 3.f);  // TAIL: a slower fall under it
      v.dClick *= 1.f - coefFor(.0025f);
      const float click = (v.rng.bi() * .55f + fastsin(v.ph * 7.f) * .45f) * v.dClick * q[4] * 1.3f;
      y = x * (v.dAmp * (1.f - q[7] * .6f) + v.dAmp2 * q[7] * .6f) + click;
      const float drive = 1.f + q[5] * q[5] * 14.f;
      if (drive > 1.05f) y = tanhish(y * drive) * .85f;
      break;
    }
    case HkSnare: {
      const float base = drumBase * v.freq;
      v.dPitch *= 1.f - coefFor(.01f + (1.f - q[2]) * .03f);
      const float hz = base * (1.f + v.dPitch * q[2] * 1.2f);
      v.ph = frac(v.ph + hz / Sr); v.ph2 = frac(v.ph2 + hz * 1.62f / Sr);
      const float body = fastsin(v.ph) * .65f + fastsin(v.ph2) * .35f;
      v.dAmp *= 1.f - coefFor(timeOf(q[3], .025f, .5f));
      v.dNoise *= 1.f - coefFor(timeOf(q[4], .04f, 1.f));
      v.dClick *= 1.f - coefFor(.002f);
      float lp, bp, hp;v.ds1.run(v.rng.bi(), lp, bp, hp);
      float nz = (bp * .8f + hp * .45f) * v.dNoise;
      const float period = Sr / std::max(40.f, base * 2.f);                     // RATTLE: the wires ring at twice the body
      const float w = v.line.tap(period);
      v.line.push(clampf(nz + w * q[6] * .82f, -2.f, 2.f));
      nz += w * q[6] * .6f;
      y = body * v.dAmp * (1.f - q[1]) * 1.3f + nz * q[1] * 1.7f + v.rng.bi() * v.dClick * q[2] * .7f;
      const float drive = 1.f + q[7] * q[7] * 10.f;
      if (drive > 1.05f) y = tanhish(y * drive) * .85f;
      break;
    }
    case HkHats: {
      static const float r808[6] = {1.f, 1.483f, 1.8f, 2.546f, 2.63f, 3.897f};
      if (v.dCount++ == 0) v.dOpen = v.rng.uni() < q[4] * q[4] * 1.2f;    // OPEN: now and then a hit rings on
      const float base = drumBase * v.freq;
      float sq = 0;
      for (int i = 0; i < 6; ++i) { auto &p = v.sp[size_t(i)];p = frac(p + base * r808[i] / Sr); sq += p < .5f ? 1.f : -1.f; }
      const float src = sq * (1.f / 6.f) * (1.f - q[5] * .7f) + v.rng.bi() * q[5] * .8f;
      float lp, bp, hp, lp2, bp2, hp2;v.ds1.run(src, lp, bp, hp); v.ds2.run(src * (1.f - q[7] * .5f) + v.rng.bi() * q[7] * q[5] * .5f, lp2, bp2, hp2);
      v.dAmp *= 1.f - coefFor(timeOf(q[1], .012f, .22f) * (v.dOpen ? 5.f : 1.f));
      float l = (bp + hp * .4f) * v.dAmp * 2.4f, rr = (bp2 + hp2 * .4f) * v.dAmp * 2.4f;
      if (q[6] > .02f) { if (--v.dHoldN <= 0) { v.dHoldN = 1 + int(q[6] * q[6] * 14.f); v.dHold = l; v.dHoldR = rr; } l = v.dHold; rr = v.dHoldR; }   // GRIT
      y = l; right = rr; stereo = true;
      break;
    }
    case HkClang: {
      static const float ratios[8] = {1.41f, 1.73f, 2.76f, 3.14f, 3.5f, 4.2f, 5.19f, 7.3f};
      const float ratio = ratios[std::clamp(int(std::lround(q[1] * 7)), 0, 7)];
      v.dPitch *= 1.f - coefFor(.03f);
      const float hz = drumBase * v.freq * (1.f + (q[7] - .5f) * 1.6f * v.dPitch);   // BEND: from above or below
      const float decay = timeOf(q[3], .05f, 2.5f);
      v.dAmp *= 1.f - coefFor(decay); v.dAmp2 *= 1.f - coefFor(decay * (1.f + q[5] * 3.f));   // RING: the partials outlast the strike
      const float idx = q[2] * q[2] * 5.f * (.3f + .7f * v.dAmp);
      v.ph2 = frac(v.ph2 + hz * ratio / Sr);
      v.ph = frac(v.ph + hz / Sr);
      const float fm = fastsin(v.ph + idx * fastsin(v.ph2) * .2f);
      v.ph3 = frac(v.ph3 + hz * (2.32f + q[4] * 1.3f) / Sr); v.gearPh = frac(v.gearPh + hz * (3.85f + q[4] * 2.4f) / Sr);
      const float part = fastsin(v.ph3) * .5f + fastsin(v.gearPh) * .35f;
      v.dClick *= 1.f - coefFor(.004f);
      float lp, bp, hp;v.ds1.run(v.rng.bi(), lp, bp, hp);
      y = fm * v.dAmp * .7f + part * v.dAmp2 * .5f + bp * v.dClick * q[6] * 2.f;
      break;
    }
    case HkBurst: {
      const int mode = std::clamp(int(std::lround(q[1] * 4)), 0, 4);
      const float base = drumBase * v.freq, decay = timeOf(q[2], .008f, 1.4f), sweep = (q[4] - .5f) * 2.f;
      v.dAmp *= 1.f - coefFor(decay); v.dPitch *= 1.f - coefFor(decay * .6f);
      float x = 0, xr = 0, lp, bp, hp;
      switch (mode) {
      case 0: v.ds1.run(v.rng.bi(), lp, bp, hp); x = bp * 1.4f + lp * .3f; v.ds2.run(v.rng.bi(), lp, bp, hp); xr = bp * 1.4f + lp * .3f; break;   // NOISE
      case 1: { const float hz = base * std::pow(2.f, v.dPitch * (2.f + std::fabs(sweep) * 5.f) * (sweep >= 0 ? 1.f : -1.f));   // ZAP
        v.ph = frac(v.ph + clampf(hz, 10.f, 18000.f) / Sr); x = tanhish(fastsin(v.ph) * (1.f + q[3] * 4.f)); xr = x; break; }
      case 2: if (v.rng.uni() < q[6] * q[6] * .3f + .002f) v.dSpark = v.rng.bi() * 2.f;   // STATIC
        v.dSpark *= .7f; v.ds1.run(v.dSpark, lp, bp, hp); x = bp * 3.f + hp * .5f; v.ds2.run(v.dSpark * (v.rng.uni() < .5f ? 1.f : -1.f), lp, bp, hp); xr = bp * 3.f + hp * .5f; break;
      case 3: { v.ph = frac(v.ph + base / Sr); const float sqw = v.ph < .5f ? 1.f : -1.f;   // CRUNCH
        x = std::round((v.rng.bi() * .55f + sqw * .6f) * (2.f + q[6] * 6.f)) / (2.f + q[6] * 6.f); x = tanhish(x * 2.f); xr = tanhish(std::round((v.rng.bi() * .55f + sqw * .6f) * 4.f) * .5f); break; }
      default: if (++v.dCount > int(Sr / (base * .25f + 40.f))) { v.dCount = 0; v.dSpark = v.rng.uni() < q[6] ? v.rng.bi() : 0.f; }   // SPARK
        v.ds1.run(v.dSpark, lp, bp, hp); x = bp * 2.f + v.dSpark * .3f; v.ds2.run(v.dSpark, lp, bp, hp); xr = bp * 2.f - v.dSpark * .3f; break;
      }
      const float drive = 1.f + q[5] * q[5] * 10.f;
      if (drive > 1.05f) { x = tanhish(x * drive); xr = tanhish(xr * drive); }
      if (q[5] > .3f) { if (--v.dHoldN <= 0) { v.dHoldN = 1 + int((q[5] - .3f) * (q[5] - .3f) * 30.f); v.dHold = x; v.dHoldR = xr; } x = v.dHold; xr = v.dHoldR; }
      y = x * v.dAmp * 1.5f; right = (x * (1.f - q[7]) + xr * q[7]) * v.dAmp * 1.5f; stereo = true;
      break;
    }
    case HkClap: {
      const int bursts = 2 + std::clamp(int(std::lround(q[2] * 4)), 0, 4);
      const int gap = int((.004f + q[1] * .018f) * Sr);
      if (v.dCount < bursts * gap && v.dCount % gap == 0) v.dClick = 1;
      const bool tail = v.dCount >= (bursts - 1) * gap;
      ++v.dCount;
      v.dClick *= 1.f - coefFor(.0035f);
      if (tail) v.dAmp *= 1.f - coefFor(timeOf(q[3], .04f, .7f));
      v.dAmp2 *= 1.f - coefFor(timeOf(q[5], .08f, 1.2f));                   // ROOM
      float lp, bp, hp, lp2, bp2, hp2;v.ds1.run(v.rng.bi(), lp, bp, hp); v.ds2.run(v.rng.bi(), lp2, bp2, hp2);
      const float env = std::max(v.dClick, tail ? v.dAmp : 0.f) * 1.9f + v.dAmp2 * q[5] * .5f;
      y = bp * env; right = (bp * .6f + bp2 * .4f) * env; stereo = true;
      const float drive = 1.f + q[6] * q[6] * 10.f;
      if (drive > 1.05f) { y = tanhish(y * drive) * .85f; right = tanhish(right * drive) * .85f; }
      break;
    }
    default: break;
    }
    (void)partner;
    if (!stereo) right = y;
    return y;
  }
  // MODAL's modes, for the frequency now (a sub-block at a time)
  void quiet() {   // every module's memory emptied
    for (auto &st : stage) { for (auto &d : st.d) if (!d.b.empty()) d.clear(); for (auto &d : st.ad) d.clear(); for (auto &s : st.svf) s.clear(); st.z.fill(0); if (st.native) st.native->clear(); }
    voice.line.clear(); voice.loop1.clear(); voice.loop2.clear(); voice.bp.clear(); voice.f1.clear(); voice.f2.clear();
    for (auto &md : voice.mode) md.y1 = md.y2 = 0;
    loopBuf.fill(0);
  }
  void tuneModes(Voice &v, const std::array<float, HolosValues> &q) {
    static const float mat[4][6] = {{1, 2, 3, 4, 5, 6}, {1, 2.756f, 5.404f, 8.933f, 13.34f, 18.64f}, {1, 1.594f, 2.136f, 2.296f, 2.653f, 2.918f}, {.5f, 1, 1.183f, 1.506f, 2, 2.514f}};
    const int m = std::clamp(int(std::lround(q[1] * 3)), 0, 3);
    const float warp = .75f + q[2] * .5f;
    const float decay = timeOf(q[4], 6.f, .08f);
    for (int i = 0; i < 6; ++i) {
      const float hz = v.freq * std::pow(mat[m][i], warp);
      auto &md = v.mode[size_t(i)];
      if (hz > Sr * .45f) { md.amp = 0; md.c1 = md.c2 = 0; continue; }
      const float t = decay / (1.f + i * .6f * (1.f - q[3]));
      const float r = std::exp(-1.f / (t * Sr));
      md.c1 = 2.f * r * std::cos(TwoPi * hz / Sr); md.c2 = r * r;
      const float tilt = std::pow(float(i + 1), -2.f + 2.5f * q[3]);
      const float pos = std::fabs(std::sin(Pi * (i + 1) * (.1f + q[5] * .8f)));
      md.amp = tilt * (.2f + .8f * pos) * std::sin(TwoPi * hz / Sr) * .5f;   // (a strike rings to the same height, whatever the decay)
    }
  }

  // ---- a processor on a sub-block (stereo, in place)
  void runStage(Stage &st, int u, float *b) {
    const auto &q = k[size_t(u)];
    const float mix = q[st.kind == HkNative ? 11 : 9];
    float dry[Sub * 2];std::memcpy(dry, b, sizeof dry);
    switch (st.kind) {
    case HkLpg: {
      const int mode = std::clamp(int(std::lround(q[2] * 2)), 0, 2);
      const float decay = coefFor(timeOf(q[1], .04f, 2.f));
      for (int i = 0; i < Sub; ++i) {
        const float want = std::max(q[0] * q[0], st.ping * (.25f + .75f * q[4]));
        st.level += (want - st.level) * (want > st.level ? .02f : decay);
        st.ping *= 1.f - decay;
        if (i == 0) for (auto &s : st.svf) s.set(60.f * std::pow(2.f, st.level * 8.5f), .6f + q[3] * 6.f);
        for (int c = 0; c < 2; ++c) {
          float lp, bp, hp;st.svf[size_t(c)].run(b[i * 2 + c], lp, bp, hp);
          b[i * 2 + c] = mode == 1 ? b[i * 2 + c] * st.level : mode == 0 ? lp : lp * (.3f + .7f * st.level);
        }
      }
      break;
    }
    case HkFilter: {
      const int mode = std::clamp(int(std::lround(q[0] * 3)), 0, 3);
      const float key = std::pow(std::max(20.f, voiceHz()) / 261.6f, q[5]);
      const float hz = 20.f * std::pow(1000.f, q[1]) * std::pow(2.f, (q[4] - .5f) * 2.f * vcaEnv * 5.f) * key;
      for (auto &s : st.svf) s.set(hz, .6f + q[2] * q[2] * 18.f);
      const float drive = 1.f + q[3] * q[3] * 8.f;
      for (int i = 0; i < Sub * 2; ++i) {
        float lp, bp, hp;st.svf[size_t(i & 1)].run(drive > 1.05f ? tanhish(b[i] * drive) / std::sqrt(drive) : b[i], lp, bp, hp);
        b[i] = mode == 0 ? lp : mode == 1 ? bp : mode == 2 ? hp : lp + hp;
      }
      break;
    }
    case HkLadder: {
      const float hz = 20.f * std::pow(1000.f, q[0]) * std::pow(2.f, (q[3] - .5f) * 2.f * vcaEnv * 5.f);
      const float g = 1.f - std::exp(-TwoPi * clampf(hz, 20.f, Sr * .4f) / Sr);
      const float res = q[1] * 3.8f, drive = 1.f + q[2] * q[2] * 6.f;
      for (int i = 0; i < Sub * 2; ++i) {
        float *z = &st.z[size_t((i & 1) * 4)];
        const float x = tanhish(b[i] * drive - res * z[3]);
        z[0] += g * (x - z[0]); z[1] += g * (z[0] - z[1]); z[2] += g * (z[1] - z[2]); z[3] += g * (z[2] - z[3]);
        b[i] = z[3] * (1.f + res * .3f) / std::sqrt(drive);
      }
      break;
    }
    case HkFolder: {
      const int type = std::clamp(int(std::lround(q[2] * 2)), 0, 2);
      const float fold = 1.f + q[0] * 6.f, sym = (q[1] - .5f) * 2.f * q[0];
      const float tone = .05f + q[3] * .9f;
      for (int i = 0; i < Sub * 2; ++i) {
        float x = b[i] * 2.f * fold + sym;
        if (type == 0) x = fastsin(x * .25f);
        else if (type == 1) { x = frac((x + 1.f) * .25f); x = 4.f * std::fabs(x - .5f) - 1.f; }
        else x = .55f * fastsin(x * .27f) + .3f * fastsin(x * .61f + .1f) + .15f * tanhish(x * 1.7f);
        b[i] = st.lp[size_t(i & 1)].lp(x * .6f, tone);
      }
      break;
    }
    case HkComb: {
      const int deg = std::clamp(int(std::lround(q[0] * 7)), 0, 7);
      const float hz = 440.f * std::pow(2.f, (degreeNote(deg, 1) - 69) / 12.f);
      const float fb = (q[1] - .5f) * 1.96f, damp = .1f + (1.f - q[2]) * .9f;
      for (int i = 0; i < Sub; ++i)
        for (int c = 0; c < 2; ++c) {
          const float period = Sr / (hz * (c ? std::pow(2.f, q[3] * .03f) : 1.f));
          const float x = st.lp[size_t(c)].lp(st.d[size_t(c)].tap(period), damp);
          const float o = b[i * 2 + c] + x * fb;
          st.d[size_t(c)].push(clampf(o, -3.f, 3.f));
          b[i * 2 + c] = o * .5f;
        }
      break;
    }
    case HkBody: {
      const auto notes = granolaBodyNotes(root, scale);
      const float fb = .985f + .0145f * q[0], bright = .2f + q[1] * .75f;
      for (int i = 0; i < Sub; ++i) {
        const float in = (b[i * 2] + b[i * 2 + 1]) * .15f;
        float l = 0, r = 0;
        for (int s = 0; s < 6; ++s) {
          const float period = Sr / (440.f * std::pow(2.f, (notes[size_t(s)] - 69) / 12.f));
          const float x = st.lp[size_t(s % 4)].lp(st.d[size_t(s)].tap(period), bright);   // (the strings share four loop filters, in pairs)
          st.d[size_t(s)].push(clampf(x * fb + in, -2.f, 2.f));
          const float pan = (s / 5.f - .5f) * q[2];
          l += x * (.5f - pan); r += x * (.5f + pan);
        }
        b[i * 2] = l * .6f; b[i * 2 + 1] = r * .6f;
      }
      break;
    }
    case HkDecimate: {
      const float levels = std::pow(2.f, 2.f + q[0] * 12.f);
      const int hold = 1 + int((1.f - q[1]) * (1.f - q[1]) * 40.f);
      for (int i = 0; i < Sub; ++i) {
        if (--st.holdCount <= 0) {
          st.holdCount = std::max(1, int(hold * (1.f + st.rng.bi() * q[2])));
          for (int c = 0; c < 2; ++c) st.hold[size_t(c)] = std::round(b[i * 2 + c] * levels) / levels;
        }
        b[i * 2] = st.hold[0]; b[i * 2 + 1] = st.hold[1];
      }
      break;
    }
    case HkTape: {
      static const float div[8] = {.25f, .5f, .75f, 1, 1.5f, 2, 3, 4};
      const float want = clampf(div[std::clamp(int(std::lround(q[0] * 7)), 0, 7)] * 60.f / bpm() * Sr, 64.f, 2.5f * Sr);
      if (st.tapeTime <= 0) st.tapeTime = want;
      const float fb = q[1] * .95f, wow = q[2] * q[2] * .006f * Sr, tone = .08f + q[3] * .8f, cross = q[4];
      for (int i = 0; i < Sub; ++i) {
        st.tapeTime += (want - st.tapeTime) * .0002f;
        st.wowPh = frac(st.wowPh + .55f / Sr); st.flutPh = frac(st.flutPh + 6.3f / Sr);
        const float t = st.tapeTime + wow * (fastsin(st.wowPh) + .25f * fastsin(st.flutPh)) + wow + 2;
        const float l = st.lp[0].lp(st.d[0].tap(t), tone), r = st.lp[1].lp(st.d[1].tap(t * (1.f + cross * .02f)), tone);
        st.d[0].push(tanhish(b[i * 2] + (l * (1 - cross) + r * cross) * fb));
        st.d[1].push(tanhish(b[i * 2 + 1] + (r * (1 - cross) + l * cross) * fb));
        b[i * 2] = l; b[i * 2 + 1] = r;
      }
      break;
    }
    case HkDiffuse: {
      static const float base[4] = {142, 107, 379, 277};
      const float size = .4f + q[0] * 2.6f, smear = .45f + q[1] * .4f, damp = .15f + (1.f - q[2]) * .8f;
      for (int i = 0; i < Sub; ++i) {
        st.lfoPh = frac(st.lfoPh + .3f / Sr);
        const float wob = 1.f + q[3] * .02f * fastsin(st.lfoPh);
        float tank[2] = {st.ad[8].tap(1500 * size * wob), st.ad[9].tap(1789 * size / wob)};
        for (int c = 0; c < 2; ++c) {
          float x = b[i * 2 + c] + st.lp[size_t(c)].lp(tank[1 - c], damp) * smear;
          for (int a = 0; a < 4; ++a) {
            auto &dl = st.ad[size_t(c * 4 + a)];
            const float dd = dl.tap(base[a] * size * (c ? 1.07f : 1.f));
            const float o = -.6f * x + dd;
            dl.push(x + .6f * o);
            x = o;
          }
          st.ad[size_t(8 + c)].push(clampf(x, -3.f, 3.f));
          b[i * 2 + c] = x;
        }
      }
      break;
    }
    case HkEnsemble: {
      const int voices = 2 + std::clamp(int(std::lround(q[2] * 2)), 0, 2);
      const float rate = .1f + q[0] * q[0] * 6.f, depth = q[1] * 220.f;
      for (int i = 0; i < Sub; ++i) {
        st.lfoPh = frac(st.lfoPh + rate / Sr);
        st.d[0].push(b[i * 2]); st.d[1].push(b[i * 2 + 1]);
        float l = 0, r = 0;
        for (int v = 0; v < voices; ++v) {
          const float ph = st.lfoPh + v / float(voices);
          l += st.d[0].tap(300 + depth * (1 + fastsin(ph)));
          r += st.d[1].tap(300 + depth * (1 + fastsin(ph + .25f)));
        }
        b[i * 2] = l / voices; b[i * 2 + 1] = r / voices;
      }
      break;
    }
    case HkNative: {
      if (!st.native) return;
      const auto &m = built.unit[size_t(u)];
      std::array<uint8_t, NativeParams> cfg{};
      const auto &info = nativeInfo(m.sub);
      for (int p = 0; p < NativeParams; ++p) {
        if (p < std::min(info.count, 11)) cfg[size_t(p)] = uint8_t(clampf(q[size_t(p)] * 100.f + .5f, 0, 100));
        else if (p < info.count) cfg[size_t(p)] = info.params[p].def;
      }
      bool moved = st.cfgFresh;
      for (int p = 0; p < NativeParams; ++p) moved |= std::abs(int(cfg[size_t(p)]) - int(st.cfg[size_t(p)])) > 0;
      if (moved && (st.cfgFresh || ++st.cfgAge >= 4)) { st.native->configure(cfg.data(), bpm()); st.cfg = cfg; st.cfgFresh = false; st.cfgAge = 0; }
      st.native->process(b, Sub);
      break;
    }
    default: return;
    }
    float lvl = 0;
    for (int i = 0; i < Sub * 2; ++i) {
      float x = b[i];
      if (!std::isfinite(x)) x = 0;
      x = dry[i] + (x - dry[i]) * mix;
      b[i] = x; lvl = std::max(lvl, std::fabs(x));
    }
    st.level = st.kind == HkLpg ? st.level : st.level * .9f + lvl * .1f;
    view.act[size_t(u)] = std::min(1.f, (st.kind == HkLpg ? st.level : lvl) * 3.f);
  }

  // ---- the modulators (a sub-block)
  void runMods(bool trig, bool barStart, float follow) {
    // DRUMATIC (the shared clock): what cycles follows the transport (clock: this sub-block's end, in frames)
    const bool synced = syncBpm > 0 && drumSeq();
    const double beatFrames = synced ? 60.0 / syncBpm * Sr : 1;
    auto crossed = [&](double len) { return std::floor(clock / len) != std::floor((clock - Sub) / len); };
    const bool beat = synced && crossed(beatFrames), sixteenth = synced && crossed(beatFrames / 4);
    auto cycleFrames = [&](float knob) { return holosSyncBeats(holosSyncOfKnob(knob)) * beatFrames; };
    for (int i = 0; i < HolosMods; ++i) {
      auto &m = mod[size_t(i)];
      const int u = HuMod1 + i;
      const auto &q = k[size_t(u)];
      const float dt = Sub / Sr;
      switch (m.kind) {
      case HkLfo: {
        const float before = m.ph;
        if (synced) { const double c = clock / cycleFrames(q[0]); m.ph = float(c - std::floor(c)); }   // (DRUMATIC: on the bar)
        else m.ph = frac(m.ph + .02f * std::pow(1000.f, q[0]) * dt);
        const bool wrapped = m.ph < before;
        const float skew = clampf(q[2], .02f, .98f);
        const float p = m.ph < skew ? m.ph / skew * .5f : .5f + (m.ph - skew) / (1 - skew) * .5f;
        const int shape = std::clamp(int(std::lround(q[1] * 5)), 0, 5);
        if (wrapped) { m.from = m.to; m.to = m.rng.bi(); m.held = m.rng.bi(); }
        switch (shape) {
        case 0: m.out = fastsin(p); break;
        case 1: m.out = 1.f - 4.f * std::fabs(p - .5f); break;
        case 2: m.out = 2.f * p - 1.f; break;
        case 3: m.out = p < .5f ? 1.f : -1.f; break;
        case 4: m.out = m.held; break;
        default: m.out = m.from + (m.to - m.from) * (.5f - .5f * std::cos(Pi * m.ph)); break;
        }
        break;
      }
      case HkFunction: {
        const int mode = std::clamp(int(std::lround(q[3] * 4)), 0, 4);
        bool fire = false;
        if (trig) { ++m.notes; fire = mode == 0 || (mode == 1 && m.notes % 2 == 0) || (mode == 2 && m.notes % 4 == 0) || (mode == 4 && m.rng.uni() < .5f); }
        if (mode == 3 && m.stage == 0 && (!synced || beat)) fire = true;   // (DRUMATIC: a CYCLE starts on the beat)
        if (fire) m.stage = 1;
        const float rise = timeOf(q[0], .002f, 4.f), fall = timeOf(q[1], .002f, 8.f);
        if (m.stage == 1) { m.env += dt / rise; if (m.env >= 1) { m.env = 1; m.stage = 2; } }
        else if (m.stage == 2) { m.env -= dt / fall; if (m.env <= 0) { m.env = 0; m.stage = 0; } }
        const float c = (q[2] - .5f) * 2.f;
        m.out = c >= 0 ? std::pow(m.env, 1.f + c * 3.f) : 1.f - std::pow(1.f - m.env, 1.f - c * 3.f);
        break;
      }
      case HkUncertain: {
        bool step;
        if (synced) { const long long c = (long long)std::floor(clock / cycleFrames(q[0])); step = c != m.cycle; m.cycle = c; }
        else { m.ph += .02f * std::pow(1000.f, q[0]) * dt; step = m.ph >= 1; }
        if (step) {
          m.ph -= std::floor(m.ph);
          static const int loops[9] = {0, 2, 3, 4, 5, 6, 8, 12, 16};
          const int len = loops[std::clamp(int(std::lround(q[2] * 8)), 0, 8)];
          if (m.rng.uni() < q[3]) {
            float next = m.rng.bi();
            if (len) { m.memAt = (m.memAt + 1) % len; if (m.rng.uni() < .3f || m.memory[size_t(m.memAt)] == 0) m.memory[size_t(m.memAt)] = next; else next = m.memory[size_t(m.memAt)]; }
            m.to = next;
          }
        }
        m.out += (m.to - m.out) * (1.f - std::pow(q[1], .25f) * .995f);
        break;
      }
      case HkLorenz: {
        const float rho = 20.f + q[1] * 20.f, h = .0005f + q[0] * q[0] * .02f;
        for (int s = 0; s < 2; ++s) {
          const float dx = 10.f * (m.ly - m.lx), dy = m.lx * (rho - m.lz) - m.ly, dz = m.lx * m.ly - 2.6667f * m.lz;
          m.lx += dx * h; m.ly += dy * h; m.lz += dz * h;
        }
        if (!std::isfinite(m.lx + m.ly + m.lz)) { m.lx = .1f; m.ly = m.lz = 0; }
        const int axis = std::clamp(int(std::lround(q[2] * 2)), 0, 2);
        m.out = clampf(axis == 0 ? m.lx / 20.f : axis == 1 ? m.ly / 27.f : (m.lz - 25.f) / 25.f, -1.f, 1.f);
        break;
      }
      case HkFollower: {
        const float x = std::min(1.f, follow * (1.f + q[2] * 8.f));
        const float a = coefFor(timeOf(q[0], .002f, .5f) / Sub), r = coefFor(timeOf(q[1], .01f, 3.f) / Sub);
        m.follow += (x - m.follow) * (x > m.follow ? a : r);
        m.out = m.follow;
        break;
      }
      case HkBounce: {
        const int kick = std::clamp(int(std::lround(q[2] * 2)), 0, 2);
        if ((kick == 0 && trig) || (kick == 1 && barStart) || (kick == 2 && barStart && barCount % 4 == 0)) m.v = 1.2f + m.rng.uni() * .4f;
        m.v -= (2.f + q[0] * 18.f) * dt;
        m.h += m.v * dt;
        if (m.h <= 0) { m.h = 0; m.v = -m.v * (.95f - q[1] * .6f); if (m.v < .05f) m.v = 0; }
        if (!synced || sixteenth) m.out = clampf(m.h, 0.f, 1.f);   // (DRUMATIC: the bounce steps on the sixteenths)
        break;
      }
      case HkLink: {   // another row of DRUMATIC: its contour, its hits (each a kick of a short envelope), or its level
        const int src = std::clamp(int(std::lround(q[0] * 7)), 0, HolosRowsMax - 1), signal = std::clamp(int(std::lround(q[1] * 2)), 0, 2);
        const HolosRowSignal *sg = ctxNow && ctxNow->rows && src != ctxNow->self ? &ctxNow->rows[src] : nullptr;
        float x = 0;
        m.env *= std::exp(-dt / .12f);
        if (sg) {
          if (signal == 0) x = sg->env;
          else if (signal == 1) { for (int h = 0; h < sg->hits; ++h) if (sg->at[size_t(h)] > m.heard) { m.heard = sg->at[size_t(h)]; m.env = std::max(m.env, sg->velocity[size_t(h)]); } x = m.env; }
          else x = sg->level * 2.f;
        }
        x = std::min(1.f, x * (.4f + q[3] * 2.6f));
        m.follow += (x - m.follow) * coefFor(timeOf(q[2], .001f, .8f) / Sub);
        m.out = m.follow;
        break;
      }
      default: m.out = 0; break;
      }
      view.mod[size_t(i)] = m.out;
      view.act[size_t(u)] = std::fabs(m.out);
    }
  }
};

HolosRack::HolosRack() : impl(std::make_unique<Impl>()) {}
HolosRack::~HolosRack() = default;
const HolosView &HolosRack::view() const { return impl->view; }
const HolosRowSignal &HolosRack::signal() const { return impl->sig; }
const HolosPatch &HolosRack::built() const { return impl->built; }
int HolosRack::root() const { return impl->root; }
int HolosRack::scale() const { return impl->scale; }
uint64_t HolosRack::serial() const { return impl->serial; }
size_t HolosRack::bytes() const { return impl->bytes; }

std::shared_ptr<HolosRack> HolosRack::make(const HolosPatch &patch, int root, int scale, uint64_t serial) {
  std::shared_ptr<HolosRack> r(new HolosRack);
  auto &m = *r->impl;
  m.built = patch; holosCheck(m.built);
  m.root = ((root % 12) + 12) % 12; m.scale = scale; m.serial = serial ? serial : 1;
  m.view.serial = m.serial;
  { const uint16_t mask = scaleMask(scale); m.stepCount = 0; for (int i = 0; i < 12; ++i) if (mask >> i & 1) m.steps[size_t(m.stepCount++)] = i; if (!m.stepCount) { m.stepCount = 1; m.steps[0] = 0; } }
  const auto &h = m.built;
  m.rng.s = h.unit[HuSeq].seed ^ 0x51u; m.seqRng.s = h.unit[HuSeq].seed ? h.unit[HuSeq].seed : 7;
  m.reg.fill(-1);
  if (h.unit[HuSeq].kind == HkLine) {
    const int style = std::clamp(int(h.unit[HuSeq].sub), 0, GranolaSynthStyles - 1);
    const auto design = granolaDrawLine(h.unit[HuSeq].seed, style);
    m.line = granolaLine(design, h.unit[HuSeq].seed, scaleMask(scale), m.lineTicks, style);
  }
  m.voice.make(h.unit[HuVoice].kind, h.unit[HuVoice].seed);
  if (h.unit[HuVoice].kind == HkEngine) {
    GranolaSynth s;
    s.engine = h.unit[HuVoice].sub; s.recipe = h.unit[HuVoice].sub2;
    if (s.engine == GeHybrid || s.engine == GeMetalbox) granolaDrawSynthSound(s, s.recipe, h.unit[HuVoice].seed);
    s.seed = h.unit[HuVoice].seed ? h.unit[HuVoice].seed : 1;
    m.engine = GranolaInstrument::make(s, m.root, 1.f);
    m.voice.engine = m.engine.get();
  }
  if (h.unit[HuPartner].kind != HkNone) m.partner.make(h.unit[HuPartner].kind, h.unit[HuPartner].seed ^ 0x77u);
  m.phase.make(1024);
  for (int i = 0; i < 3; ++i) m.stage[size_t(i)].make(h.unit[size_t(HuStageA + i)].kind, h.unit[size_t(HuStageA + i)].seed, h.unit[size_t(HuStageA + i)].sub);
  for (int i = 0; i < HolosMods; ++i) { auto &md = m.mod[size_t(i)]; md.kind = h.unit[size_t(HuMod1 + i)].kind; md.rng.s = h.unit[size_t(HuMod1 + i)].seed ? h.unit[size_t(HuMod1 + i)].seed : uint32_t(i + 9); }
  // what it holds
  size_t bytes = sizeof(HolosRack::Impl);
  auto add = [&](const Delay &d) { bytes += d.b.size() * sizeof(float); };
  add(m.voice.line); add(m.voice.loop1); add(m.voice.loop2); add(m.partner.line); add(m.partner.loop1); add(m.partner.loop2); add(m.phase);
  for (auto &st : m.stage) { for (auto &d : st.d) add(d); for (auto &d : st.ad) add(d); }
  m.bytes = bytes;
  return r;
}

void HolosRack::render(const HolosPatch &live, const HolosCtx &c, float *out, int n) {
  auto &m = *impl;
  std::memset(out, 0, sizeof(float) * size_t(n) * 2);
  m.ctxNow = &c; m.syncBpm = c.frame >= 0 && c.bpm > 0 ? c.bpm : 0.f;
  m.patternSeed = (live.unit[HuSeq].kind == HkPattern ? live : m.built).unit[HuSeq].seed;
  m.sig.hits = 0; m.sig.level *= .9f; m.sig.env *= .9f;
  const bool start = c.running && !m.wasRunning;
  // A host's block is any length (ORCHESTRA cuts its own at the bar line); the sub-blocks go on across it, whole. Where
  // the transport starts or jumps they begin anew, so that a hit on its very first frame is not passed over.
  if (start || (c.running && c.frame >= 0 && std::fabs(c.frame - m.nextFrame) > .5)) m.spareN = 0;
  m.nextFrame = c.frame + n;
  if (c.restore) { m.reg = c.restore->reg; m.walk = c.restore->walk; m.lastDegree = c.restore->degree; m.restored = true; }
  m.view.memory.reg = m.reg; m.view.memory.walk = int16_t(m.walk); m.view.memory.degree = int16_t(m.lastDegree);
  if (start) { m.pendingN = 0; m.lastStep = LLONG_MIN; m.lastHeard = c.frame >= 0 ? c.frame - 1 : -1; m.followCount = 0; m.recentHits.fill(-1e18); }
  else if (c.rewind && c.running) { m.pendingN = 0; m.lastStep = LLONG_MIN; m.lastHeard = c.frame - 1; m.recentHits.fill(-1e18); }
  if (!c.running) {
    if (m.wasRunning && m.engine) m.engine->release();
    m.wasRunning = false;
    m.gate = false;
    // the tails ring out; silent, the rack falls quiet (and nothing of them is left when it starts again)
    if (m.tailDone) {
      if (m.ms > 0) { m.quiet(); m.ms = 0; m.vcaEnv = 0; m.vcaStage = 0; }
      m.spareN = 0; m.view.out = 0; m.view.gate = 0; m.view.env = 0; for (auto &a : m.view.act) a *= .9f; return;
    }
  } else { m.stopFade = 1; m.stoppedFor = 0; m.quietFor = 0; m.tailDone = false; }
  m.wasRunning = c.running;
  if (c.trim != m.trimSerial) { m.trimSerial = c.trim; m.fast = int(2.5f * Sr / Sub); }
  const auto &h = m.built;
  const int had = std::min(m.spareN, n);
  if (had) { std::copy_n(m.spare.begin(), had * 2, out);std::copy(m.spare.begin() + had * 2, m.spare.begin() + m.spareN * 2, m.spare.begin());m.spareN -= had; }
  for (int at = had; at < n; at += Sub) {
    m.knobs(live, c);
    // ---- the SEQ
    Event ev[8];int count = 0;
    const float barLen = 60.f / m.bpm() * 4.f * Sr;
    const double barBefore = m.clock;
    if (c.running) count = m.syncBpm > 0 && m.drumSeq() ? m.eventsSynced(ev, c.frame + at) : m.events(ev, start && at == 0);
    if (c.hush) count = 0;
    if (m.syncBpm > 0 && m.drumSeq()) m.clock = c.frame + at + Sub;
    const bool barStart = c.running && (int(m.clock / barLen) != int(barBefore / barLen) || (start && at == 0));
    if (barStart) ++m.barCount;
    bool trig = false;
    const bool drum = holosIsDrum(m.voice.kind);
    const int voiceOct = drum ? 0 : m.stepped(HuVoice, 0) - 2;
    // ---- the voice, its partner, the VCA, a sample at a time
    float buf[Sub * 2];
    float glideC = m.drumSeq() ? 1.f : coefFor(std::pow(m.val(HuSeq, 3), 2.f) * 1.f + .0005f);
    int e = 0;
    if (m.voice.kind == HkModal) m.tuneModes(m.voice, m.k[HuVoice]);
    if (drum) { m.drumBase = holosDrumHz(m.voice.kind, m.k[HuVoice][0]); m.prepDrum(m.voice, m.k[HuVoice]); }
    // the ENGINE: its notes queued at their frames, its block rendered
    float eng[Sub * 2]{};
    if (m.voice.engine) {
      for (int i = 0; i < count; ++i) {
        const int note = ev[i].note + 12 * voiceOct + c.transpose;
        const int length = int(std::min<float>(float(ev[i].length) * (.25f + m.val(HuVoice, 1) * 1.5f), 8.f * Sr));
        m.voice.engine->note(ev[i].at, length, note, int(ev[i].velocity * 127));
      }
      m.voice.engine->render(eng, Sub);
    }
    const auto &pq = m.k[HuPartner];
    const float partnerRatio = std::pow(2.f, float(m.stepped(HuPartner, 0) - 2) + (pq[9] - .5f) * 2.f / 12.f);
    const int cross = m.stepped(HuPartner, 11);
    const float depth = pq[10];
    if (cross == HxFilter) m.crossSvf.set(std::max(40.f, m.voiceHz() * 2.f), .7f + depth * 4.f);
    float vlevel = 0;
    for (int i = 0; i < Sub; ++i) {
      while (e < count && ev[e].at <= i) {
        const auto &x = ev[e++];
        // (a drum: its pitch as a ratio of TUNE, the key's root and PITCH's degree above it)
        const float hz = drum ? std::pow(2.f, (x.note + c.transpose - 48 - m.root) / 12.f) : 440.f * std::pow(2.f, (x.note + 12 * voiceOct + c.transpose - 69) / 12.f);
        m.voice.target = hz;
        if (drum) m.voice.freq = hz;
        if (!x.legato || !m.gate) {
          m.voice.trig(x.velocity); m.vcaStage = 1; m.vcaVel = x.velocity; m.shareTo = x.share; trig = true; m.stage[0].ping = m.stage[1].ping = m.stage[2].ping = x.velocity;
          if (m.sig.hits < 16 && c.frame >= 0) { m.sig.at[size_t(m.sig.hits)] = c.frame + at + i; m.sig.velocity[size_t(m.sig.hits)] = x.velocity; ++m.sig.hits; }
        }
        m.gate = true; m.gateLeft = float(x.length); m.noteNow = x.note;
        if (m.voice.freq <= 0 || m.notesPlayed++ == 0) m.voice.freq = hz;
      }
      if (m.gate && (m.gateLeft -= 1) <= 0) m.gate = false;
      m.voice.freq += (m.voice.target - m.voice.freq) * glideC;
      // the VCA: attack, decay to sustain while the gate is held, release
      const auto &vq = m.k[HuVca];
      if (m.vcaStage == 1) { m.vcaEnv += (1.05f - m.vcaEnv) * coefFor(timeOf(vq[0], .001f, 4.f)); if (m.vcaEnv >= 1) { m.vcaEnv = 1; m.vcaStage = 2; } }
      else if (m.vcaStage == 2) { m.vcaEnv += (vq[2] - m.vcaEnv) * coefFor(timeOf(vq[1], .005f, 8.f)); }
      if (!m.gate && m.vcaStage != 0) m.vcaStage = 3;
      if (m.vcaStage == 3) { m.vcaEnv *= 1.f - coefFor(timeOf(vq[3], .005f, 8.f)); if (m.vcaEnv < 1e-5f) { m.vcaEnv = 0; m.vcaStage = 0; } }
      float r = 0;
      float l = m.voice.engine ? eng[i * 2] : m.voiceSample(m.voice, m.k[HuVoice], false, r);
      if (m.voice.engine) r = eng[i * 2 + 1];
      // the partner crosses it
      if (m.partner.kind != HkNone) {
        m.partner.freq = m.voiceHz() * partnerRatio;
        float pr = 0;const float p = m.voiceSample(m.partner, pq, true, pr);
        switch (cross) {
        case HxRing: l = l * (1 - depth) + l * p * depth * 1.6f; r = r * (1 - depth) + r * pr * depth * 1.6f; break;
        case HxAmp: l *= 1 - depth * .5f + depth * .5f * p; r *= 1 - depth * .5f + depth * .5f * pr; break;
        case HxPhase: { m.phase.push((l + r) * .5f); const float side = (l - r) * .5f; const float pm = m.phase.tap(200 + depth * 180 * p); l = pm + side; r = pm - side; break; }
        default: { float lp, bp, hp;m.crossSvf.run((l + r) * .5f, lp, bp, hp); const float side = (l - r) * .5f; const float y = lp + bp * p * depth; l = y + side; r = y - side; break; }
        }
        m.view.act[HuPartner] = std::max(m.view.act[HuPartner] * .999f, std::fabs(p));
      }
      vlevel = std::max(vlevel, std::fabs(l));
      // VELOCITY, DRIVE, COLOUR (a low pass that closes with the contour, the way a vactrol does)
      m.share += (m.shareTo - m.share) * .02f;
      const float amp = m.vcaEnv * (1.f - vq[4] + vq[4] * m.vcaVel) * m.share;
      const float drive = 1.f + vq[5] * vq[5] * 6.f;
      const float colourHz = 120.f * std::pow(150.f, 1.f - vq[6] + vq[6] * m.vcaEnv);
      const float cc = clampf(1.f - std::exp(-TwoPi * colourHz / Sr), .001f, 1.f);
      if (drive > 1.05f) { l = tanhish(l * drive) / std::sqrt(drive); r = tanhish(r * drive) / std::sqrt(drive); }
      float &zl = m.colourL, &zr = m.colourR;
      zl += (l - zl) * cc; zr += (r - zr) * cc;
      const float wet = vq[6] > .02f;
      buf[i * 2] = (wet ? zl : l) * amp; buf[i * 2 + 1] = (wet ? zr : r) * amp;
    }
    m.view.act[HuVoice] = std::max(m.view.act[HuVoice] * .9f, std::min(1.f, vlevel * 2.f));
    m.view.act[HuVca] = m.vcaEnv;
    m.view.act[HuSeq] = m.gate ? 1.f : m.view.act[HuSeq] * .8f;
    float follow = 0;for (int i = 0; i < Sub * 2; ++i) follow = std::max(follow, std::fabs(buf[i]));
    // ---- the processors, as the layout wires them
    const float loopGain = m.val(HuOut, 2) * .92f;
    switch (h.layout) {
    case HlFeedback: {
      for (int i = 0; i < Sub * 2; ++i) buf[i] += m.loopBuf[size_t(i)] * loopGain;
      m.runStage(m.stage[0], HuStageA, buf);
      m.runStage(m.stage[1], HuStageB, buf);
      for (int i = 0; i < Sub * 2; ++i) {   // round the loop: the DC taken out, the level held
        const float x = buf[i];
        m.dc[size_t(i & 1)] = x - m.dcIn[size_t(i & 1)] + .995f * m.dc[size_t(i & 1)]; m.dcIn[size_t(i & 1)] = x;
        m.loopBuf[size_t(i)] = tanhish(m.dc[size_t(i & 1)] * 1.2f);
      }
      m.runStage(m.stage[2], HuStageC, buf);
      break;
    }
    case HlSplit: {
      float other[Sub * 2];std::memcpy(other, buf, sizeof other);
      m.runStage(m.stage[0], HuStageA, buf);
      m.runStage(m.stage[1], HuStageB, other);
      const float bal = m.val(HuOut, 3);
      for (int i = 0; i < Sub * 2; ++i) buf[i] = buf[i] * std::sqrt(1.f - bal) + other[i] * std::sqrt(bal);
      m.runStage(m.stage[2], HuStageC, buf);
      break;
    }
    default:
      for (int s = 0; s < 3; ++s) m.runStage(m.stage[size_t(s)], HuStageA + s, buf);
      break;
    }
    // ---- the modulators (for the next sub-block)
    m.runMods(trig, barStart, follow);
    // ---- OUT: TILT, DRIVE, WIDTH, LEVEL, the trim
    const auto &oq = m.k[HuOut];
    const float tiltAmt = (oq[4] - .5f) * 2.f, drive = 1.f + oq[5] * oq[5] * 5.f, width = oq[1] * 2.f;
    const float level = std::pow(10.f, (oq[0] - .5f) * 12.f / 20.f);   // (6 dB each way)
    float sum = 0, high = 0;
    for (int i = 0; i < Sub; ++i) {
      float l = buf[i * 2], r = buf[i * 2 + 1];
      m.tilt += ((l + r) * .5f - m.tilt) * .11f;   // (about 800 Hz)
      const float lowL = m.tilt;
      l += (l - lowL) * tiltAmt - lowL * tiltAmt * .5f; r += (r - lowL) * tiltAmt - lowL * tiltAmt * .5f;
      if (drive > 1.05f) { l = tanhish(l * drive) / std::sqrt(drive); r = tanhish(r * drive) / std::sqrt(drive); }
      const float mid = (l + r) * .5f, side = (l - r) * .5f * width;
      l = mid + side; r = mid - side;
      sum += l * l + r * r;
      m.lowTone += (mid - m.lowTone) * .0309f;   // (what is above about 220 Hz: how bright the drum is)
      high += (l - m.lowTone) * (l - m.lowTone) + (r - m.lowTone) * (r - m.lowTone);
      buf[i * 2] = l; buf[i * 2 + 1] = r;
    }
    // the trim: the patch brought near 0.1 RMS, slowly (quickly after it is new); silence never raised
    const float blockMs = sum / (Sub * 2);
    if (!std::isfinite(blockMs)) {   // something blew up: the rack starts again quiet
      m.quiet(); m.ms = 0; m.highMs = 0; m.lowTone = 0;
      continue;
    }
    // (the level follows the loud passages: up at once, down slowly, so a burst after a rest is not raised into the ceiling)
    const float a = blockMs > m.ms ? (m.fast > 0 ? .1f : .03f) : (m.fast > 0 ? .004f : .0005f);
    m.ms += (blockMs - m.ms) * a;
    m.highMs += (high / (Sub * 2) - m.highMs) * a;
    if (m.fast > 0) --m.fast;
    if (m.ms > 1e-7f && c.running) {
      // DRUMATIC: at the same RMS a hat or a clap sounds far louder than a kick, so a kick stands higher and a bright
      // drum lower, by how much of it lies above 220 Hz
      float home = .16f;
      if (h.family == 1) { const float bright = clampf(m.highMs / m.ms, 0, 1); home = .12f * (h.unit[HuVoice].kind == HkKick ? 1.6f - .45f * bright : 1.f - .4f * bright); }
      const float want = clampf(home / std::sqrt(m.ms), .01f, 10.f);
      m.trim += (want - m.trim) * (want < m.trim ? .05f : m.fast > 0 ? .02f : .0015f);
    }
    if (m.fadeIn < 1) m.fadeIn = std::min(1.f, m.fadeIn + Sub / (.03f * Sr));
    if (!c.running) {
      m.stoppedFor += float(Sub) / Sr;
      if (m.stoppedFor > HolosTailSeconds) m.stopFade = std::max(0.f, m.stopFade - Sub / (2.f * Sr));
    }
    const float stopGain = m.stopFade * m.stopFade;
    float peak = 0;
    for (int i = 0; i < Sub * 2; ++i) {
      float x = buf[i] * m.trim * level * m.fadeIn * stopGain;
      const float ax = std::fabs(x);
      if (ax > .7f) x = (x > 0 ? 1.f : -1.f) * (.7f + .3f * tanhish((ax - .7f) / .3f));   // the ceiling
      buf[i] = x;peak = std::max(peak, std::fabs(x));
    }
    if (!c.running) {   // (four seconds under -90 dB: the longest echo's gap has passed)
      m.quietFor = peak < 3e-5f ? m.quietFor + float(Sub) / Sr : 0.f;
      if (m.quietFor > 4.f || m.stopFade <= 0) m.tailDone = true;
    }
    m.view.act[HuOut] = std::min(1.f, peak * 1.5f);
    m.view.out = m.view.out * .8f + peak * .2f;
    // the scope: a point every few sub-blocks' worth
    for (int i = 0; i < Sub; i += 8) {
      if (++m.scopeDec < 2) continue;
      m.scopeDec = 0;
      std::memmove(m.view.scope.data(), m.view.scope.data() + 1, sizeof(float) * (HolosScope - 1));
      m.view.scope[HolosScope - 1] = clampf((buf[i * 2] + buf[i * 2 + 1]) * .7f, -1.f, 1.f);
    }
    const int now = std::min(Sub, n - at);
    std::copy_n(buf, now * 2, out + at * 2);
    if (now < Sub) { m.spareN = Sub - now;std::copy(buf + now * 2, buf + Sub * 2, m.spare.begin()); }
  }
  m.view.gate = m.gate ? 1.f : 0.f; m.view.env = m.vcaEnv; m.view.note = m.noteNow;
  m.sig.level = std::max(m.sig.level, m.view.out);
  m.sig.env = holosIsDrum(m.voice.kind) ? m.voice.dAmp * m.vcaEnv : m.vcaEnv;
}
} // namespace amalthea
