// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's audio (arsonist_dsp.hpp).
#include "speakers.hpp"
#include "dj_filter.hpp"
#include "arsonist_dsp.hpp"
#include "arsonist_synth.hpp"
#include "studio.hpp"
#include <filesystem>
#include "arsonist_gen.hpp"
#include "core.hpp"
#include "effects.hpp"
#include "granola_synth.h"
#include "studio_recorder.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#ifdef __linux__
#include <pthread.h>
#include <sched.h>
#endif
namespace amalthea {
// GRANOLA's curves (granola.cpp), the GRAINS panel's too.
float granolaSizeSeconds(float v);
float granolaDensityHz(float v);
float granolaSpraySeconds(float v);
namespace {
constexpr int Rate = 44100, Chunk = 32;
constexpr int Latency = 352;   // 8 ms: every event is this late, so a performer can be early as well as late
inline float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }

struct Rand {
  uint32_t s;
  explicit Rand(uint32_t seed = 1) : s(seed ? seed : 1) {}
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  float uni() { return float(next() & 0xffffff) / float(0x1000000); }
  float bi() { return uni() * 2 - 1; }
  float gauss() { return (uni() + uni() + uni() + uni() - 2.f) * 1.22f; }
};

// ------------------------------------------------------------------------------------------------ a sampled voice
// Plays one zone: Hermite-interpolated at any rate (pitch, bends, vibrato), an envelope, the palm mute's damping and
// low-pass, a loop for sustained instruments. Mono into one buffer, stereo with pan, or a drum hit's four channels
// (CLOSE and ROOM stereo) mixed by the kit's ROOM.
struct Voice {
  const ArsZone *z = nullptr;
  const int16_t *pcm = nullptr;
  int ch = 1, stage = 0;            // 0 free, 1 sounding, 2 releasing
  double pos = 0, rate = 1, rateTo = 1;
  float glideCoef = 0;              // per sample toward rateTo (0: none)
  int glideWait = 0;
  float gain = 0, env = 0, attackStep = 1, release = 0.999f, damp = 1;
  float lp = 0, lpC = 1, lpTarget = 1, lpMove = 0;   // a one-pole low-pass (coefficient 1: open)
  float lp2 = 0;
  float vibPhase = 0, vibStep = 0, vibDepth = 0, vibRamp = 0;
  int delay = 0;
  int64_t left = -1;                // samples until the release (-1: rings until stopped)
  int string = -1, instrument = -1;
  uint32_t age = 0;
  float panL = 0.707f, panR = 0.707f;
  bool loop = false;
  float scale = 1.f / 32768.f;
  const ArsPack *pack = nullptr;    // (whose zone: the prefetcher is asked for what is missing)
  uintptr_t okFrom = 0, okUntil = 0; // the samples found in memory (arsResident)
  bool starved = false;             // this chunk's samples were not in memory: silent, asked for
  // Whether the samples this chunk reads are in memory. Not: the voice plays on silently (its time kept) and says so.
  bool ready(int n) {
    if (delay >= n || !pcm) return true;
    const double speed = std::max(rate, rateTo) * (vibDepth > 0 ? 1.1 : 1.0);
    int64_t i0 = std::max<int64_t>(0, int64_t(pos) - 1), i1 = int64_t(pos + speed * double(n - std::max(0, delay))) + 3;
    const int64_t len = int64_t(z->length);
    // A loop that wraps in this chunk reads two short pieces: its end and its start.
    int64_t w0 = 0, w1 = 0;
    if (loop && z->loopEnd > z->loopStart && i1 >= int64_t(z->loopEnd)) { w0 = std::max<int64_t>(0, int64_t(z->loopStart) - 1); w1 = std::min(len, w0 + (i1 - int64_t(z->loopEnd)) + 4); i1 = std::min<int64_t>(i1, int64_t(z->loopEnd) + 3); }
    i1 = std::min(i1, len);i0 = std::min(i0, i1);
    bool in = i1 <= i0 || arsResident(pcm + size_t(i0) * size_t(ch), size_t(i1 - i0) * size_t(ch) * 2, okFrom, okUntil);
    if (in && w1 > w0) { uintptr_t f = 0, u = 0; in = arsResident(pcm + size_t(w0) * size_t(ch), size_t(w1 - w0) * size_t(ch) * 2, f, u); }
    if (in) return true;
    starved = true;
    const int played = n - std::max(0, delay);
    delay = std::max(0, delay - n);
    pos += rate * double(played);
    if (!loop && pos + 2 >= double(z->length)) stage = 0;
    return false;
  }
  void stop(float seconds) {
    if (stage == 0) return;
    stage = 2;release = std::exp(-1.f / (Rate * std::max(seconds, 0.0005f)));
  }
  inline float tap(int i, int c) const {
    int len = int(z->length);
    if (i < 0) i = 0;
    if (i >= len) { if (!loop) return 0; i = int(z->loopStart) + (i - int(z->loopEnd)) % std::max(1, int(z->loopEnd - z->loopStart)); }
    return float(pcm[size_t(i) * size_t(ch) + size_t(c)]);
  }
  inline float read(int c, int i, float f) const {
    float y0 = tap(i - 1, c), y1 = tap(i, c), y2 = tap(i + 1, c), y3 = tap(i + 2, c);
    float c1 = 0.5f * (y2 - y0), c2 = y0 - 2.5f * y1 + 2.f * y2 - 0.5f * y3, c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);
    return ((c3 * f + c2) * f + c1) * f + y1;
  }
  // mode 0: mono into a; 1: stereo (a, b) with pan; 2: drums: a, b stereo from CLOSE * wc + ROOM * wr.
  void render(float *a, float *b, int n, int mode, float wc = 1, float wr = 0) {
    if (stage == 0) return;
    if (!ready(n)) return;
    for (int k = 0; k < n; ++k) {
      if (delay > 0) { --delay; continue; }
      int i = int(pos);float f = float(pos - double(i));
      if (loop && z->loopEnd > z->loopStart && pos >= double(z->loopEnd)) { pos -= double(z->loopEnd - z->loopStart); i = int(pos); f = float(pos - double(i)); }
      if (!loop && i + 2 >= int(z->length)) { stage = 0; return; }
      // The envelope: attack, then the damping (palm mutes die fast), then the release.
      if (stage == 1) { env += attackStep; if (env > 1) env = 1; env *= damp; if (left >= 0 && --left < 0) stage = 2; }
      else { env *= release; if (env < 0.0003f) { stage = 0; return; } }
      if (lpMove != 0) { lpC += (lpTarget - lpC) * lpMove; }
      float g = env * gain * scale;
      double r = rate;
      if (vibDepth > 0) { vibPhase += vibStep; if (vibPhase > 1) vibPhase -= 1; vibRamp = std::min(1.f, vibRamp + 1.f / (Rate * 0.4f)); r *= 1.0 + double(vibDepth * vibRamp * std::sin(6.2831853f * vibPhase)); }
      if (glideWait > 0) --glideWait; else if (glideCoef > 0) rate += (rateTo - rate) * double(glideCoef);
      if (mode == 0) {
        float x = (rate == 1.0 && f == 0) ? float(pcm[size_t(i)]) : read(0, i, f);
        lp += (x - lp) * lpC;lp2 += (lp - lp2) * lpC;
        a[k] += (lpC < 0.999f ? lp2 : x) * g;
      } else if (mode == 1) {
        float l = read(0, i, f), rr = ch > 1 ? read(1, i, f) : l;
        a[k] += l * g * panL;b[k] += rr * g * panR;
      } else {
        const int16_t *p = pcm + size_t(i) * 4;
        a[k] += (float(p[0]) * wc + float(p[2]) * wr) * g;b[k] += (float(p[1]) * wc + float(p[3]) * wr) * g;
      }
      pos += r;
    }
  }
};
float lpCoef(float hz) { return 1.f - std::exp(-6.2831853f * hz / Rate); }

// ------------------------------------------------------------------------------------------------ a guitarist
// Six strings (five on a bass): each new note on a string chokes the one sounding there (a few milliseconds), as the
// hand does. The picking is humanised by the performer's TIGHTNESS and DYNAMICS.
struct Player {
  Voice v[20];
  int cur[6] = {-1, -1, -1, -1, -1, -1};
  uint32_t age = 1, rr = 0;
  Rand rnd;
  float buf[Chunk]{};
  float detune = 1;   // the second guitarist's few cents
  std::array<int8_t, 6> frets{};uint32_t strings = 0;
  int pick() {
    int best = 0;uint32_t oldest = ~0u;
    for (int k = 0; k < 20; ++k) { if (v[k].stage == 0) return k; if (v[k].stage == 2 && v[k].age < oldest) { oldest = v[k].age; best = k; } }
    if (oldest != ~0u) return best;
    for (int k = 0; k < 20; ++k) if (v[k].age < oldest) { oldest = v[k].age; best = k; }
    return best;
  }
  void play(const ArsPack *pack, const ArsNote &n, int delay, double stepFrames, int shift, bool bass, const ArsTrack &tr) {
    if (!pack) return;
    int s = std::clamp<int>(n.string, 0, 5);
    int key = n.note + shift;
    float dyn = tr.dynamics, tight = tr.tightness;
    int vel = int(float(n.vel) * (1.f + rnd.bi() * 0.18f * dyn) - ((n.flags & AfUp) ? 7 : 0));
    vel = std::clamp(vel, 10, 127);
    int artic = bass ? (n.artic == AaDead ? 1 : 0) : s + 1;
    int zi = pack->find(0, key, vel, bass ? (artic ? 2 : 1) : artic, rr++);
    if (bass && zi >= 0 && artic == 0 && pack->zoneAt(zi).artic != 0) zi = pack->find(0, key, vel, 0, rr);
    if (zi < 0) return;
    const ArsZone &z = pack->zoneAt(zi);
    bool legato = n.artic == AaLegato || n.artic == AaSlide;
    // The strum: a chord's strings struck one after another (down: low to high; up: high to low).
    int strumGap = n.length <= 1.01f ? int(Rate * (0.0004f + 0.0006f * (1 - tight))) : int(Rate * (0.003f + 0.006f * (1 - tight)));
    int place = (n.flags & AfUp) ? 5 - n.strum : n.strum;
    int jitter = int(rnd.gauss() * (1 - tight) * 0.007f * Rate);
    int when = std::max(0, delay + Latency + place * strumGap + std::clamp(jitter, -Latency, Latency));
    // The string's last note: choked (a crossfade for a legato).
    if (cur[s] >= 0 && v[cur[s]].stage != 0 && v[cur[s]].string == s) {
      v[cur[s]].delay = 0;   // (it is sounding)
      Voice &o = v[cur[s]];
      if (o.stage == 1) { o.left = std::max<int64_t>(0, when); o.release = std::exp(-1.f / (Rate * (legato ? 0.006f : 0.0035f))); }
    }
    int k = pick();
    Voice &x = v[k];
    x = Voice{};
    x.z = &z;x.pcm = pack->pcm(z);x.pack = pack;x.ch = pack->channels();x.stage = 1;x.string = s;x.age = age++;
    x.delay = when;
    double semis = double(key - int(z.keycenter)) + double(z.tune) / 100.0;
    x.rate = x.rateTo = std::pow(2.0, semis / 12.0) * double(detune);
    // Where the pick lands: a little into the sample, never twice the same (the attack changes with it).
    x.pos = legato ? 0.012 * Rate : double(rnd.next() % uint32_t((n.flags & AfUp) ? 70 : 40));
    float velGain = std::pow(float(vel) / 127.f, 1.4f);
    x.gain = velGain * z.gain * (legato ? 0.75f : 1.f) * (bass ? 0.9f : 1.f);
    x.attackStep = legato ? 1.f / (Rate * 0.004f) : 1.f / (Rate * 0.0007f);
    x.release = std::exp(-1.f / (Rate * 0.03f));
    x.left = (n.flags & AfRing) ? int64_t(std::max(1.0, double(n.length) * stepFrames)) + int64_t(Rate * 2) : int64_t(std::max(64.0, double(n.length) * stepFrames * 1.02));
    if (n.artic == AaPalm) {
      float tau = 0.22f - 0.17f * tr.mute;   // seconds
      x.damp = std::exp(-1.f / (Rate * tau));
      x.lpC = lpCoef(4200);x.lpTarget = lpCoef(450 + 600 * (1 - tr.mute));x.lpMove = lpCoef(60);
      x.gain *= 1.15f;
    } else if (n.artic == AaDead) {
      x.damp = std::exp(-1.f / (Rate * 0.02f));x.lpC = lpCoef(1500);
    }
    if (n.flags & AfVibrato) { x.vibStep = (5.2f + rnd.uni()) / Rate; x.vibDepth = 0.012f; }
    if (n.flags & AfBend) { x.rateTo = x.rate * std::pow(2.0, double(n.bend) / 12.0); x.glideWait = int(Rate * 0.08f); x.glideCoef = 1.f / (Rate * 0.05f); }
    if (n.artic == AaSlide) { x.rate = x.rateTo * std::pow(2.0, -2.0 / 12); x.glideCoef = 1.f / (Rate * 0.02f); }
    cur[s] = k;
    frets[size_t(s)] = n.fret;strings |= 1u << s;
  }
  void render(int n) {
    std::fill(buf, buf + n, 0.f);
    uint32_t sounding = 0;
    for (auto &x : v) { if (x.stage) { x.render(buf, nullptr, n, 0); if (x.stage == 1 && x.string >= 0) sounding |= 1u << x.string; } }
    strings = sounding;
  }
  void silence() { for (auto &x : v) x.stop(0.02f); }
  void letGo() { for (auto &x : v) x.stop(0.35f); }   // (STOP: the strings die away, a second or two)
};

// ------------------------------------------------------------------------------------------------ the drummer
struct Drummer {
  Voice v[48];
  int map[ArsDrums];
  std::vector<uint64_t> recent;
  Rand rnd{0x5151};
  uint32_t age = 1;
  float l[Chunk]{}, r[Chunk]{};
  const ArsPack *kit = nullptr;
  ArsPrefetcher *pf = nullptr;   // (the engine's)
  void setKit(const ArsPack *k) {
    if (k == kit) return;
    kit = k;
    for (auto &x : v) x.stage = 0;
    for (auto &m : map) m = -1;
    if (!kit) return;
    recent.assign(size_t(kit->instruments()), 0);
    for (int i = 0; i < kit->instruments(); ++i) { int role = kit->instrument(i).role; if (role < ArsDrums && map[role] < 0) map[role] = i; }
    // What the kit lacks, the nearest piece it has plays.
    static const int Fallback[ArsDrums][3] = {{-1}, {-1}, {AdSnare, -1}, {AdHatPedal, AdRide, -1}, {AdHatClosed, AdCrash, -1}, {AdHatClosed, -1},
                                              {AdCrash, AdHatClosed, -1}, {AdRide, -1}, {AdCrash2, AdChina, AdRide}, {AdCrash, AdChina, -1}, {AdCrash2, AdCrash, -1},
                                              {AdCrash, AdCrash2, -1}, {AdTom2, AdTom3, -1}, {AdTom1, AdTom3, -1}, {AdTom4, AdTom2, -1}, {AdTom3, AdTom2, -1}};
    for (int pass = 0; pass < 3; ++pass)
      for (int p = 0; p < ArsDrums; ++p) if (map[p] < 0) for (int f : Fallback[p]) { if (f < 0) break; if (map[f] >= 0) { map[p] = map[f]; break; } }
  }
  void play(const ArsNote &n, int delay, const ArsTrack &tr) {
    if (!kit) return;
    int piece = std::clamp<int>(n.note, 0, ArsDrums - 1), inst = map[piece];
    if (inst < 0) return;
    float tight = tr.tightness;
    int jitter = int(rnd.gauss() * (1 - tight) * 0.008f * Rate);
    int when = std::max(0, delay + Latency + std::clamp(jitter, -Latency, Latency));
    float vel = clampf(float(n.vel) / 127.f * (1 + rnd.bi() * 0.08f), 0.05f, 1.f);
    int zi = kit->findHit(inst, vel, recent[size_t(inst)], rnd.next());
    if (zi < 0) return;
    recent[size_t(inst)] = (recent[size_t(inst)] << 0) | (1ull << (zi & 63));
    if (__builtin_popcountll(recent[size_t(inst)]) > 6) recent[size_t(inst)] = 1ull << (zi & 63);
    // The hats choke each other; a piece never piles up more than six voices (a blast would).
    int same = 0, oldest = -1;uint32_t oldAge = ~0u;
    for (int k = 0; k < 48; ++k) {
      Voice &x = v[k];
      if (!x.stage) continue;
      if ((piece == AdHatClosed || piece == AdHatPedal) && x.instrument == map[AdHatOpen] && map[AdHatOpen] != inst) x.stop(0.04f);
      if (x.instrument == inst && x.stage == 1) { ++same; if (x.age < oldAge) { oldAge = x.age; oldest = k; } }
    }
    if (same >= 6 && oldest >= 0) v[oldest].stop(0.015f);
    int slot = -1;
    for (int k = 0; k < 48 && slot < 0; ++k) if (!v[k].stage) slot = k;
    if (slot < 0) { oldAge = ~0u; for (int k = 0; k < 48; ++k) if (v[k].age < oldAge) { oldAge = v[k].age; slot = k; } }
    const ArsZone &z = kit->zoneAt(zi);
    Voice &x = v[slot];
    x = Voice{};x.z = &z;x.pcm = kit->pcm(z);x.pack = kit;x.ch = 4;x.stage = 1;x.instrument = inst;x.age = age++;x.delay = when;
    x.gain = z.gain * kit->instrument(inst).gain * (0.8f + 0.2f * vel);x.attackStep = 1;x.left = -1;
    if (pf) pf->push(kit, &z, uint32_t(Rate * 3));   // the rest of the hit, read while its locked head plays
  }
  // A beat ahead: every hit the coming notes might choose, asked of the card.
  void warm(const ArsNote &n) {
    if (!kit || !pf) return;
    const int piece = std::clamp<int>(n.note, 0, ArsDrums - 1), inst = map[piece];
    if (inst < 0) return;
    int c[24];
    const int count = kit->hitCandidates(inst, float(n.vel) / 127.f, 0.1f, c, 24);
    for (int i = 0; i < count; ++i) {
      if (std::find(warmed, warmed + warmedN, c[i]) != warmed + warmedN) continue;   // (once a pass: a blast repeats)
      if (warmedN < 96) warmed[warmedN++] = c[i];
      pf->push(kit, &kit->zoneAt(c[i]), uint32_t(Rate));
    }
  }
  int warmed[96]{}, warmedN = 0;
  void render(int n, float room) {
    std::fill(l, l + n, 0.f);std::fill(r, r + n, 0.f);
    float wc = std::sqrt(1 - room) * 1.2f, wr = std::sqrt(room) * 1.1f;
    for (auto &x : v) if (x.stage) x.render(l, r, n, 2, wc, wr);
  }
};

// ------------------------------------------------------------------------------------------------ the orchestra
struct Section {
  Voice v[32];
  uint32_t age = 1;
  Rand rnd{0x0c0c};
  float l[Chunk]{}, r[Chunk]{};
  void play(const ArsPack *pack, int inst, const ArsNote &n, int delay, double stepFrames, int shift, float attack, float rel, int octave) {
    if (!pack || inst >= pack->instruments()) return;
    int key = n.note + shift + octave;
    int zi = pack->find(std::max(0, inst), key, n.vel, 0, rnd.next());
    if (zi < 0) return;
    const ArsZone &z = pack->zoneAt(zi);
    int slot = -1;uint32_t oldest = ~0u;
    for (int k = 0; k < 32; ++k) { if (!v[k].stage) { slot = k; break; } if (v[k].age < oldest) { oldest = v[k].age; slot = k; } }
    Voice &x = v[slot];
    x = Voice{};x.z = &z;x.pcm = pack->pcm(z);x.pack = pack;x.ch = pack->channels();x.stage = 1;x.age = age++;x.delay = delay + Latency;
    x.rate = std::pow(2.0, (double(key - int(z.keycenter)) + double(z.tune) / 100.0) / 12.0);
    x.loop = z.loopEnd > z.loopStart;
    x.gain = z.gain * std::pow(float(n.vel) / 127.f, 1.2f) * 0.8f;
    x.attackStep = 1.f / (Rate * attack);x.release = std::exp(-1.f / (Rate * rel));
    x.left = int64_t(double(n.length) * stepFrames);
    float p = clampf(float(key - 60) / 30.f, -0.6f, 0.6f);   // low left, high right, as an orchestra sits
    x.panL = std::sqrt(0.5f * (1 - p));x.panR = std::sqrt(0.5f * (1 + p));
  }
  void render(int n) {
    std::fill(l, l + n, 0.f);std::fill(r, r + n, 0.f);
    for (auto &x : v) if (x.stage) x.render(l, r, n, 1);
  }
};

// ------------------------------------------------------------------------------------------------ what is built off the audio thread
struct EngineFree { void operator()(granola_engine *e) const { granola_engine_free(e); } };
struct HybridFree { void operator()(granola_hybrid *h) const { granola_hybrid_free(h); } };
struct VapFree { void operator()(ArsVap *v) const { arsVapFree(v); } };
struct FmFree { void operator()(ArsFmKit *k) const { arsFmKitFree(k); } };
// GRANULAR (PLAY MODE): what the engine played, the last seconds (stereo, a ring the grains read), and the key's
// intervals HARMONY throws grains over. Made off the audio thread when the mode is on.
constexpr int GrainRing = int(44100 * (ArsGrainSeconds + 2.5f));
struct GrainStore {
  std::vector<float> ring = std::vector<float>(size_t(GrainRing) * 2, 0.f);
  std::vector<int> harmony;
};
// GRANOLA's three windows (SMOOTH, FLAT, STRUCK), SHAPE morphing across them.
constexpr int GrainTable = 1024;
struct GrainWindows {
  std::array<float, GrainTable + 2> hann{}, tukey{}, struck{};
  GrainWindows() {
    for (int i = 0; i <= GrainTable + 1; ++i) {
      const double x = std::min(1.0, double(i) / GrainTable), pi = 3.14159265358979;
      hann[size_t(i)] = float(.5 - .5 * std::cos(2 * pi * x));
      constexpr double taper = .18;
      tukey[size_t(i)] = float(x < taper ? .5 - .5 * std::cos(pi * x / taper) : x > 1 - taper ? .5 - .5 * std::cos(pi * (1 - x) / taper) : 1);
      constexpr double rise = .035;
      const double tail = x < rise ? .5 - .5 * std::cos(pi * x / rise) : std::exp(-6.9 * (x - rise) / (1 - rise));
      struck[size_t(i)] = float(tail * (x > .97 ? (1 - x) / .03 : 1));
    }
  }
};
const GrainWindows &grainWindows() { static const GrainWindows w; return w; }
struct TrackBuild {
  std::array<std::shared_ptr<Rig>, 2> rig;
  std::array<RigPatch, 2> rigBuilt;   // the patch each rig was made for (the UI thread compares against it, not the rig)
  std::shared_ptr<granola_engine> obrador;
  std::shared_ptr<granola_hybrid> hive;
  std::shared_ptr<ArsVap> vap;
  std::shared_ptr<ArsFmKit> fm;uint32_t fmSeed = 0;   // FM DRUMS: the machine's kit (drawn from the track's synthSeed)
  std::shared_ptr<GrainStore> grains;int grainScale = -1;   // GRANULAR
  int synthEngine = -1, synthRecipe = -1;uint32_t synthSeed = 0;
};
struct Bank { std::array<TrackBuild, ArsonistTracks> t; };
// A change that makes a rig's unit anew (a pedal's kind, the amp, its tubes or voicing, the cabinet): Rig::set would
// allocate, so a new rig is built off the audio thread.
bool rigStructural(const RigPatch &a, const RigPatch &b) {
  for (int k = 0; k < RigPedals; ++k) if (a.pedal[size_t(k)].kind != b.pedal[size_t(k)].kind) return true;
  return a.amp != b.amp || a.tube != b.tube || a.stack != b.stack || a.cab != b.cab;
}
bool usesRig(int engine) { return engine == AeRhythm || engine == AeLead || engine == AeBass || engine == AeObrador || engine == AeHive || engine == AeVap; }
bool rigActive(const ArsTrack &t) {
  if (t.engine == AeRhythm || t.engine == AeLead || t.engine == AeBass) return true;
  for (auto &p : t.rig.pedal) if (p.kind != RpNone && p.on) return true;
  return false;
}

// The track's lane: its instruments, the transport's pointer into its part.
struct Lane {
  Player a, b;          // the guitarists (b: the second, doubled)
  Drummer drums;
  Section orch;
  float l[Chunk]{}, r[Chunk]{}, mono[Chunk]{};
  size_t next = 0;      // the next note of the part
  // CLOCK (build 155) other than x1: the part's own position (its steps) and next note, free-running over the riff's
  // repeats, back to its start with each new part.
  double cpos = 0;size_t cnext = 0;
  float meter = 0;
  float hive[Chunk]{}, eng[Chunk * 2]{};
  // The synths play whole groups of 32 frames. Where a host cuts its block (at a bar line) what a group makes beyond it
  // begins the next one: `ahead` frames of it, so many is the synth's clock before the member's.
  float over[Chunk * 2]{};int ahead = 0;const void *aheadOf = nullptr;
  int early(const void *synth) const { return synth == aheadOf ? ahead : 0; }
  template <class Make> void synth(const void *who, int n, Make &&make) {   // make: a group into `eng`, stereo; n frames into l and r
    if (who != aheadOf) { aheadOf = who;ahead = 0; }
    int k = std::min(ahead, n);
    for (int i = 0; i < k; ++i) { l[i] = over[i * 2];r[i] = over[i * 2 + 1]; }
    std::copy(over + k * 2, over + ahead * 2, over);ahead -= k;
    if (k == n) return;
    make();
    const int at = k;for (; k < n; ++k) { l[k] = eng[(k - at) * 2];r[k] = eng[(k - at) * 2 + 1]; }
    ahead = Chunk - (n - at);std::copy(eng + (n - at) * 2, eng + Chunk * 2, over);
  }
  // GRANULAR: the cloud's grains (reading the track build's ring), where the ring is written, the next onset.
  struct Grain { double pos = 0, inc = 1; float phase = 0, phaseInc = 0, mix = 0, gl = 1, gr = 1; int left = 0; const float *wa = nullptr, *wb = nullptr; };
  std::array<Grain, 32> grain{};int grains = 0, ringAt = 0;double toNext = 0;uint32_t grainRng = 0x2545f491u;const void *ringOf = nullptr;
  // The leveller: how loud this member plays while it plays (a gated running power), and the gain that brings it to
  // its engine's place in the mix. A random rig or synth can be 30 dB louder or quieter than the last one; the band
  // keeps its balance. Rests and tails (well under the running level) leave the estimate alone: no pumping.
  float lvlPow = 0, lvlGain = 1, lvlLearn = 0, lvlSum = 0;int lvlCount = 0;   // lvlLearn: seconds of playing heard since the sound changed
  const void *lvlKey[3]{};int lvlEngine = -1, lvlKit = -1, lvlRecipe = -1;
  void level(const ArsTrack &tr, const void *k0, const void *k1, const void *k2, float target, int n) {
    if (tr.engine != lvlEngine || k0 != lvlKey[0] || k1 != lvlKey[1] || k2 != lvlKey[2] || tr.kit != lvlKit || tr.recipe != lvlRecipe) {
      lvlEngine = tr.engine;lvlKey[0] = k0;lvlKey[1] = k1;lvlKey[2] = k2;lvlKit = tr.kit;lvlRecipe = tr.recipe;lvlLearn = 0;
    }
    for (int k = 0; k < n; ++k) lvlSum += ln2(l[k], r[k]);
    lvlCount += n;
    if (lvlCount >= int(Rate * 0.05f)) {   // judged over 50 ms windows (a drum's decay belongs to its hit)
      const float pw = lvlSum / float(lvlCount), dt = float(lvlCount) / Rate;
      lvlSum = 0;lvlCount = 0;
      if (std::isfinite(pw) && pw > 1e-9f && pw > lvlPow * 0.03f) {   // playing (not a rest, not a tail)
        if (lvlLearn <= 0 || lvlPow <= 0) lvlPow = pw;
        const float tau = lvlLearn < 1.5f ? 0.3f : 3.f;
        lvlPow += (pw - lvlPow) * (1 - std::exp(-dt / tau));
        lvlLearn += dt;
      }
    }
    const float want = lvlPow > 0 ? std::clamp(target / std::sqrt(lvlPow), 0.125f, 8.f) : 1.f;
    const float g0 = lvlGain, a = 1 - std::exp(-float(n) / (Rate * (lvlLearn < 1.5f ? 0.05f : 0.5f)));
    lvlGain += (want - lvlGain) * a;
    for (int k = 0; k < n; ++k) { const float g = g0 + (lvlGain - g0) * float(k + 1) / float(n); l[k] *= g; r[k] *= g; }
  }
  static float ln2(float a, float b) { return 0.5f * (a * a + b * b); }
  // LFOS (build 163): each LFO's phase, its sample and hold and drift, what it was set to last (a new shape or
  // phase starts it again); its value now; the offsets on the member's destinations this callback.
  std::array<double, ArsLfos> lfoPhase{};
  std::array<float, ArsLfos> held{}, drift{}, driftTarget{}, lfoNow{};
  std::array<GranolaLfo, ArsLfos> lfoSeen = [] { std::array<GranolaLfo, ArsLfos> a{};for (auto &l : a) l.shape = 0xff;return a; }();
  uint32_t lfoRng = 0x9e3779b9u;
  std::array<float, ArsLfoDests> off{};
  // What the mix, the kit and the cloud read: the member's own values, moved (pan, width, delay, reverb, room), the
  // mix's eased a chunk at a time (no zipper) from where they were.
  float pan = 0, width = 1, delay = 0, reverb = 0, room = 0.55f;
  float panNow = 0, delayNow = 0, reverbNow = 0;bool mixSeen = false;
  std::array<float, 8> grainMod{};
  // The rig set from the moved patch (adopt() leaves it alone meanwhile), and the patch each rig was last set to.
  bool rigModulated = false;
  RigPatch rigPatch;std::array<const void *, 2> rigFor{};
  float lfoRand() { uint32_t &x = lfoRng; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return float(x >> 8) * (1.f / 16777216.f) * 2 - 1; }
};
} // namespace

// ------------------------------------------------------------------------------------------------ the engine
struct ArsonistAudio::Impl {
  // Handed over by swapping pointers under the mutex: the audio thread never copies, allocates or frees a state, a
  // bank or packs; what it lets go of waits in the pending slots for the UI thread to drop (the next submit).
  std::mutex pendingMutex;
  std::shared_ptr<const ArsonistState> pending, patchPtr = std::make_shared<ArsonistState>();
  const ArsonistState *pp = patchPtr.get();
  std::shared_ptr<Bank> pendingBank, bank, lastBuilt;   // lastBuilt: the UI thread's own (what the next build starts from)
  bool fresh = false, packsFresh = false;
  std::shared_ptr<ArsonistPacks> packs, pendingPacks;
  std::array<Lane, ArsonistTracks> lane;
  // The transport.
  bool running = false;
  int section = 0, repeat = 0;
  double step = 0;
  int8_t lastRiff = -1;
  uint64_t seenStart = 0;
  float limitGain = 1;MasterCompressor compressor;
  float hpL = 0, hpR = 0, hpXL = 0, hpXR = 0;
  std::atomic<StudioRecorder *> recorder{nullptr};
  float stem[ArsonistTracks][512]{};
  // What report() hands back.
  std::mutex reportMutex;
  int repSection = -1, repRepeat = 0;double repStep = 0;bool repPlaying = false;uint32_t repEnded = 0, repCue = 0;
  std::array<float, ArsonistTracks> repMeter{};std::array<uint32_t, ArsonistTracks> repStrings{};
  std::array<std::array<int8_t, 6>, ArsonistTracks> repFrets{};std::array<float, ArsonistTracks> repGate{};
  ArsPrefetcher prefetch;
  uint32_t prefetchBeat = ~0u;

  // Two workers share the members with the audio thread. Woken once per callback (render), they spin between its
  // chunks for the next one (a chunk is 0.7 ms: a condition variable per chunk would cost more than it saves), and
  // sleep again when the callback is done.
  std::array<std::thread, 2> workers;
  std::mutex wakeMutex;std::condition_variable wake;
  uint64_t callbacks = 0;bool exiting = false;
  std::atomic<bool> inCallback{false};
  std::atomic<uint32_t> chunkSeq{0};
  std::atomic<int> nextTrack{ArsonistTracks}, doneTracks{ArsonistTracks};
  int chunkFrames = 0;
  static void realtime() {
#ifdef __linux__
    sched_param priority{};priority.sched_priority = 11;pthread_setschedparam(pthread_self(), SCHED_FIFO, &priority);
#endif
#if defined(__aarch64__)
    uint64_t fpcr;asm volatile("mrs %0, fpcr" : "=r"(fpcr));fpcr |= uint64_t(1) << 24;asm volatile("msr fpcr, %0" ::"r"(fpcr));
#endif
  }
  static void relax() {
#if defined(__aarch64__)
    asm volatile("yield");
#elif defined(__x86_64__)
    __builtin_ia32_pause();
#endif
  }
  ArsonistProfile prof;   // (the tools': the last callback's timings)
  std::array<uint64_t, ArsonistTracks> firedCount{};
  std::array<std::atomic<float>, ArsonistTracks> trackTime{};
  // The master DELAY and REVERB (GRANOLA's), fed by the members' sends; set again when their settings change.
  EffectBuses buses{false};GranolaFx fxSeen;bool fxConfigured = false;int64_t busQuiet = int64_t(1) << 40;
  float delayBus[Chunk * 2]{}, reverbBus[Chunk * 2]{};
  SpeakerTracks spread;   // SPEAKERS (build 189): the members spread over the channels
  float *chans = nullptr;uint16_t present = 3;bool spreads = false;   // (this render's)
  // PARLIAMENT (build 159): the members only (tracks()), their sends kept for the host's own master, no master here.
  bool hosted = false;float hostDelay[512]{}, hostReverb[512]{};
  // PARLIAMENT (hold()): the members held (playing, waiting for their bar). Hosted, every member keeps its own place in
  // the riff (its CLOCK's lane, at its own factor), from the riff's first step each time it starts.
  uint32_t hostHeld = 0;std::array<bool, ArsonistTracks> memberOn{};
  std::array<float, ArsonistTracks> hostGain = [] { std::array<float, ArsonistTracks> a;a.fill(1.f);return a; }();
  // The order the members are claimed in: the heaviest of the last callback first, so a heavy one is never left for
  // last (set before the workers wake, read after they see the chunk).
  // LFOS (build 163): the beats since the song started (running on, at the last tempo, while stopped), as they
  // were at this callback's start; the chunk being rendered (the members move their sound on its first).
  double lfoBeats = 0, lfoBase = 0;float lfoTempo = 120;int cbFrames = 256, chunkAt = 0;
  std::array<std::array<float, ArsLfos>, ArsonistTracks> repLfo{};
  std::array<int, ArsonistTracks> order{0, 1, 2, 3, 4, 5, 6, 7};
  static_assert(ArsonistTracks == 8, "order lists every member");
  static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
  void share() {
    for (int k; (k = nextTrack.fetch_add(1, std::memory_order_acq_rel)) < ArsonistTracks;) {
      const int t = order[size_t(k)];
      const double t0 = now();
      renderTrack(t, chunkFrames);   // (read after the claim: the claim saw this chunk's size)
      trackTime[size_t(t)].store(trackTime[size_t(t)].load(std::memory_order_relaxed) + float(now() - t0), std::memory_order_relaxed);
      doneTracks.fetch_add(1, std::memory_order_acq_rel);
    }
  }
  Impl() {
    for (auto &w : workers) w = std::thread([this] {
      realtime();
      uint64_t seen = 0;
      while (true) {
        { std::unique_lock<std::mutex> lock(wakeMutex); wake.wait(lock, [&] { return callbacks != seen || exiting; }); if (exiting) return; seen = callbacks; }
        uint32_t chunk = 0;
        while (inCallback.load(std::memory_order_acquire)) {
          const uint32_t c = chunkSeq.load(std::memory_order_acquire);
          if (c != chunk) { chunk = c; share(); } else relax();
        }
      }
    });
  }
  ~Impl() { { std::lock_guard<std::mutex> lock(wakeMutex); exiting = true; } wake.notify_all(); for (auto &w : workers) if (w.joinable()) w.join(); }
  // The voices that found their samples missing this chunk: the prefetcher asked for the next second of each.
  void askOne(Voice &x) {
    if (!x.starved) return;
    x.starved = false;++starvedCount;
    if (x.pack && x.z) prefetch.push(x.pack, x.z, uint32_t(Rate), uint32_t(std::max(0.0, x.pos)));
  }
  uint64_t starvedCount = 0;
  void askMissing() {
    for (auto &ln : lane) {
      for (auto &x : ln.a.v) askOne(x);
      for (auto &x : ln.b.v) askOne(x);
      for (auto &x : ln.drums.v) askOne(x);
      for (auto &x : ln.orch.v) askOne(x);
    }
  }
  // Every member over n frames, shared with the workers (the audio thread works too, and waits for the last).
  void runTracks(int n) {
    chunkFrames = n;
    doneTracks.store(0, std::memory_order_relaxed);
    nextTrack.store(0, std::memory_order_release);
    chunkSeq.fetch_add(1, std::memory_order_acq_rel);
    const double t0 = now();
    share();
    while (doneTracks.load(std::memory_order_acquire) < ArsonistTracks) relax();
    prof.tracks += now() - t0;
  }
  const ArsRiff *riffNow() const {
    int k = pp->loopRiff ? pp->riffSelected : (section >= 0 && section < ArsonistArrangement ? pp->song[size_t(section)].riff : -1);
    if (k < 0 || k >= ArsonistRiffs || !pp->riff[size_t(k)].drawn) return nullptr;
    return &pp->riff[size_t(k)];
  }
  // Every lane's pointer to its first note at or after the step (after the parts or the riff changed).
  void seek() {
    const ArsRiff *rf = riffNow();
    for (int t = 0; t < ArsonistTracks; ++t) {
      Lane &ln = lane[size_t(t)];ln.next = 0;ln.cnext = 0;
      if (!rf) continue;
      const auto &notes = rf->part[size_t(t)].notes;
      while (ln.next < notes.size() && double(notes[ln.next].start) < step - 1e-9) ++ln.next;
      if (ln.cpos >= double(rf->steps())) ln.cpos = std::fmod(ln.cpos, double(std::max(1, rf->steps())));
      while (ln.cnext < notes.size() && double(notes[ln.cnext].start) < ln.cpos - 1e-9) ++ln.cnext;
    }
  }
  void clockReset() { for (auto &ln : lane) { ln.cpos = 0; ln.cnext = 0; } }
  // A member on its own CLOCK (factor f): the riff's [from, to) is f times as many of its part's steps, from where
  // its part is, wrapping at the part's end; each note placed in the chunk at its own pace (a step: stepFrames / f).
  void clocked(int t, const ArsPart &p, bool on, double from, double to, int base, double stepFrames, double f, int steps) {
    Lane &ln = lane[size_t(t)];
    const double span = (to - from) * f;double done = 0;
    for (int guard = 0; guard < 64 && span - done > 1e-9; ++guard) {
      const double a = ln.cpos, b = std::min(double(steps), a + (span - done));
      while (ln.cnext < p.notes.size() && double(p.notes[ln.cnext].start) < b) {
        const ArsNote &n = p.notes[ln.cnext++];
        if (double(n.start) < a - 1e-6 || !on) continue;
        trigger(t, n, base + int((done + double(n.start) - a) / f * stepFrames), stepFrames / f);
      }
      done += b - a;ln.cpos = b;
      if (ln.cpos >= double(steps) - 1e-9) { ln.cpos = 0; ln.cnext = 0; }
    }
  }
  uint32_t seenCue = 0;
  // A snapshot recalled while playing (cueAtBar): the state sent waits for the bar playing to end (waitBar), and goes
  // in at the chunk after it (barReached).
  bool waitBar = false, barReached = false;
  // MANUAL (build 155): a state carrying the next row's sound waits for the song to reach that row (heldSection),
  // and goes in at the chunk where the row starts (sectionReached).
  int heldSection = -1;bool sectionReached = false;
  void swapIn() {   // (pendingMutex held, fresh)
    const bool wasPlaying = pp->playing;
    std::swap(patchPtr, pending);pp = patchPtr.get();std::swap(bank, pendingBank);fresh = false;
    if (pp->cue != seenCue) { seenCue = pp->cue; section = std::clamp(pp->cueSection, 0, std::max(0, pp->sections() - 1)); step = 0; repeat = 0; clockReset(); if (pp->playing && running) for (int t = 0; t < ArsonistTracks; ++t) leave(t); }
    if (pp->playing && !wasPlaying) start();
    if (!pp->playing && wasPlaying) stopAll();
    if (step >= (riffNow() ? riffNow()->steps() : 1)) step = 0;
    seek();
  }
  void swapAtBar() {
    if (!pendingMutex.try_lock()) return;   // (the next chunk tries again)
    if (fresh) swapIn();
    waitBar = barReached = sectionReached = false;heldSection = -1;
    pendingMutex.unlock();
  }
  void adopt() {
    if (!pendingMutex.try_lock()) return;
    if (packsFresh) { std::swap(packs, pendingPacks); packsFresh = false; for (auto &ln : lane) { ln.drums.kit = nullptr; for (auto &v : ln.drums.v) v.stage = 0; ln.a.silence(); ln.b.silence(); for (auto &v : ln.orch.v) v.stage = 0; } }
    if (fresh) {
      waitBar = pending->cue != seenCue && pending->cueAtBar && pending->playing && pp->playing && running && riffNow();
      heldSection = !waitBar && pending->trackSection >= 0 && pending->cue == seenCue && pending->playing && pp->playing && running &&
                    pending->trackSection != section ? pending->trackSection : -1;
      if (!waitBar && heldSection < 0) swapIn();
    }
    pendingMutex.unlock();
    // The rigs follow their knobs (a structural change came built in the bank).
    // (a rig an LFO moves is set by its member, from the moved patch: renderTrack)
    if (bank) for (int t = 0; t < ArsonistTracks; ++t) if (!lane[size_t(t)].rigModulated) for (auto &rg : bank->t[size_t(t)].rig) if (rg && !rg->structural(pp->track[size_t(t)].rig)) rg->set(pp->track[size_t(t)].rig);
    if (!fxConfigured || pp->fx != fxSeen) {   // (as DRUMATIC: the same units, the same sound)
      fxSeen = pp->fx;fxConfigured = true;
      MasterSettings m;
      m.extra[8] = {{uint8_t(fxSeen.delayTime), uint8_t(fxSeen.delayFeedback), 100}};
      m.extra[9] = {{uint8_t(fxSeen.reverbDecay), uint8_t(fxSeen.reverbLow), uint8_t(fxSeen.reverbHigh)}};
      m.reverbSpace = {{uint8_t(fxSeen.reverbPredelay), uint8_t(fxSeen.reverbWidth), 20, 75}};
      buses.configureMaster(m);buses.setDelayColor(fxSeen.delayTone);
    }
  }
  void start() {
    running = true;step = 0;repeat = 0;sinceStop = -1;clockReset();lfoBeats = 0;
    if (section < 0 || section >= pp->sections()) section = 0;
    seek();
  }
  // A member stops playing (a snapshot or a part without it, its seat stopped): what it was playing is let go as a
  // player would, never cut. The strings ring and die away, the orchestra lets go, the synths release; the drums ring.
  std::array<bool, ArsonistTracks> voiced{};   // (the member played in the last chunk)
  void leave(int t) {
    Lane &ln = lane[size_t(t)];
    ln.a.letGo();ln.b.letGo();for (auto &x : ln.orch.v) x.stop(0.9f);
    if (!bank) return;   // (the synths: their own release, as a key let go)
    auto &b = bank->t[size_t(t)];
    if (b.obrador) granola_engine_release(b.obrador.get());
    if (b.hive) granola_hybrid_release(b.hive.get());
    if (b.vap) arsVapRelease(b.vap.get());
  }
  uint32_t endedCount = 0;
  // STOP lets go of the notes and their tails ring: guitars and bass die away as strings left to ring (never cut), the
  // orchestra lets go as a section would, drums ring out. The synths (OBRADOR, HIVE, VAP) release and ring three
  // seconds, then fade over four: their drones and swells release over many seconds, a hum left behind.
  int64_t sinceStop = -1;   // frames since STOP (-1: playing, or long faded)
  static constexpr float StopHold = 3.f, StopFade = 4.f;
  void stopAll() {
    running = false;section = 0;step = 0;repeat = 0;sinceStop = 0;
    for (auto &ln : lane) { ln.a.letGo(); ln.b.letGo(); for (auto &x : ln.orch.v) x.stop(0.9f); }
    for (int t = 0; t < ArsonistTracks; ++t) if (bank && bank->t[size_t(t)].obrador) granola_engine_release(bank->t[size_t(t)].obrador.get());
    for (int t = 0; t < ArsonistTracks; ++t) if (bank && bank->t[size_t(t)].hive) granola_hybrid_release(bank->t[size_t(t)].hive.get());
    for (int t = 0; t < ArsonistTracks; ++t) if (bank && bank->t[size_t(t)].vap) arsVapRelease(bank->t[size_t(t)].vap.get());
  }
  bool audible(int t) const {
    const auto &tr = pp->track[size_t(t)];
    bool solo = false;for (auto &x : pp->track) solo |= x.solo;
    return tr.playing && !tr.mute_ && (tr.solo || !solo) && !(hosted && (hostHeld >> t & 1));
  }
  // A note of track t's part, `delay` frames into this chunk.
  void trigger(int t, const ArsNote &n, int delay, double stepFrames) {
    ++firedCount[size_t(std::clamp(t, 0, ArsonistTracks - 1))];
    if (!packs) return;
    const ArsTrack &tr = pp->track[size_t(t)];
    Lane &ln = lane[size_t(t)];
    int shift = arsonistTuningShift(pp->tuning);
    switch (tr.engine) {
      case AeRhythm: case AeLead:
        ln.a.play(packs->guitar.get(), n, delay, stepFrames, shift, false, tr);
        if (tr.doubled) ln.b.play(packs->guitar.get(), n, delay, stepFrames, shift, false, tr);
        break;
      case AeBass: ln.a.play(packs->bass.get(), n, delay, stepFrames, shift, true, tr); break;
      case AeDrums: {
        // The kit chosen, else the first there is (a card may lack a pack).
        const ArsPack *kit = packs->kit[size_t(std::clamp(tr.kit, 0, ArsonistKits - 1))].get();
        for (int k = 0; !kit && k < ArsonistKits; ++k) kit = packs->kit[size_t(k)].get();
        ln.drums.setKit(kit);ln.drums.pf = &prefetch;ln.drums.play(n, delay, tr);
        break;
      }
      case AeFmDrums: if (bank && bank->t[size_t(t)].fm) { auto *k = bank->t[size_t(t)].fm.get(); arsFmKitHit(k, n.note, arsFmKitClock(k) - ln.early(k) + delay + Latency, n.vel); } break;
      case AeOrchestra: {
        static const float Attack[ArsOrchestras] = {0.25f, 0.3f, 0.05f, 0.01f, 0.08f, 0.3f}, Release[ArsOrchestras] = {0.6f, 0.5f, 0.3f, 0.15f, 0.25f, 0.6f};
        int sec = std::clamp(tr.recipe, 0, ArsOrchestras - 1);
        auto play = [&](const ArsPack *p, int inst, int oct) { ln.orch.play(p, inst, n, delay, stepFrames, shift, Attack[sec], Release[sec], oct); };
        switch (sec) {
          case AoChoir: play(packs->choir.get(), 0, 0); break;
          case AoStrings: play(packs->strings.get(), 0, 0); break;
          case AoTremoloStrings: play(packs->strings.get(), 1, 0); break;
          case AoOrgan: play(packs->organ.get(), 0, 0); break;
          case AoBrass: play(packs->brass.get(), 0, -12); break;
          default: play(packs->choir.get(), 0, 0); play(packs->strings.get(), 0, -12); break;
        }
        break;
      }
      case AeObrador: if (bank && bank->t[size_t(t)].obrador) { auto *e = bank->t[size_t(t)].obrador.get(); granola_engine_note(e, granola_engine_clock(e) - ln.early(e) + delay + Latency, int32_t(std::max(64.0, double(n.length) * stepFrames)), n.note + shift, n.vel); } break;
      case AeVap: if (bank && bank->t[size_t(t)].vap) { auto *v = bank->t[size_t(t)].vap.get(); arsVapNote(v, arsVapClock(v) - ln.early(v) + delay + Latency, int32_t(std::max(64.0, double(n.length) * stepFrames)), n.note + shift, n.vel); } break;
      case AeHive: if (bank && bank->t[size_t(t)].hive) { auto *h = bank->t[size_t(t)].hive.get(); granola_hybrid_note(h, granola_hybrid_clock(h) - ln.early(h) + delay + Latency, int32_t(std::max(64.0, double(n.length) * stepFrames)), n.note + shift, n.vel); } break;
      default: break;
    }
  }
  // The notes of every track in [from, to) of the riff (steps), `offset` frames into the chunk at `from`.
  void events(const ArsRiff &rf, double from, double to, int base, double stepFrames, bool lastRepeat, bool firstRepeat) {
    const ArsSection &sec = pp->song[size_t(section)];
    const ArsSection *prev = !pp->loopRiff && section > 0 ? &pp->song[size_t(section - 1)] : nullptr;
    int steps = rf.steps();
    for (int t = 0; t < ArsonistTracks; ++t) {
      Lane &ln = lane[size_t(t)];
      const ArsPart &p = rf.part[size_t(t)];
      const int engine = pp->track[size_t(t)].engine;
      bool on = audible(t) && (rf.lineup >> t & 1);   // (a track out of the part's lineup waits)
      // ALONE: the rhythm guitars open the riff by themselves, the band joins halfway.
      if (firstRepeat && prev && prev->transition == AxAlone && engine != AeRhythm && from < steps / 2) on = false;
      if (voiced[size_t(t)] && !on) leave(t);
      voiced[size_t(t)] = on;
      const double f = arsClockFactor(pp->track[size_t(t)].clock);
      if (hosted) {
        const bool started = pp->track[size_t(t)].playing && !(hostHeld >> t & 1);
        if (started && !memberOn[size_t(t)]) { ln.cpos = 0;ln.cnext = 0; }
        memberOn[size_t(t)] = started;
        clocked(t, p, on, from, to, base, stepFrames, f, steps);continue;
      }
      if (f != 1) { clocked(t, p, on, from, to, base, stepFrames, f, steps); continue; }   // (its own pace; no fills)
      while (ln.next < p.notes.size() && double(p.notes[ln.next].start) < to) {
        const ArsNote &n = p.notes[ln.next++];
        if (double(n.start) < from - 1e-6 || !on) continue;
        // BREAK: the riff's last beat silent on its last pass (a stop); FILL: the drums' last beat a run down the toms.
        if (lastRepeat && sec.transition == AxBreak && n.start >= steps - 4) continue;
        if (lastRepeat && sec.transition == AxFill && engine == AeDrums && n.start >= steps - 4 && n.note != AdKick) continue;
        trigger(t, n, base + int((double(n.start) - from) * stepFrames), stepFrames);
      }
      if (on && engine == AeDrums) {
        for (double s = std::ceil(from - 1e-9); s < to; s += 1) {
          int si = int(s);
          int off = base + int((s - from) * stepFrames);
          if (lastRepeat && sec.transition == AxFill && si >= steps - 4 && si < steps) {
            static const int Toms[4] = {AdTom1, AdTom2, AdTom3, AdTom4};
            ArsNote f;f.note = uint8_t(Toms[si - (steps - 4)]);f.vel = uint8_t(100 + (si - (steps - 4)) * 6);trigger(t, f, off, stepFrames);
          }
          if (si == 0 && firstRepeat && prev && (prev->transition == AxCrash || prev->transition == AxFill || prev->transition == AxBreak)) {
            ArsNote c;c.note = AdCrash;c.vel = 120;trigger(t, c, off, stepFrames);
            ArsNote k;k.note = AdKick;k.vel = 115;trigger(t, k, off, stepFrames);
          }
        }
      }
    }
  }
  // Moves the transport over a chunk of n frames, firing what falls in it.
  void advance(int n) {
    int done = 0;
    for (int guard = 0; guard < 4 && done < n && running; ++guard) {
      const ArsRiff *rf = riffNow();
      if (!rf) { stopAll(); break; }
      double stepFrames = Rate * 60.0 / (double(rf->tempo) * 4.0);
      double steps = rf->steps();
      double span = double(n - done) / stepFrames;
      double to = std::min(step + span, steps);
      double bar = steps;   // waiting for the bar's end: the transport goes no further this chunk
      if (waitBar) { const double each = double(rf->bar()); bar = std::min(steps, (std::floor(step / each + 1e-9) + 1) * each); to = std::min(to, bar); }
      const ArsSection &sec = pp->song[size_t(section)];
      bool lastRepeat = !pp->loopRiff && repeat + 1 >= sec.repeats, firstRepeat = repeat == 0;
      events(*rf, step, to, done, stepFrames, lastRepeat, firstRepeat);
      done += int((to - step) * stepFrames + 0.5);
      step = to;
      const bool atBar = waitBar && step >= bar - 1e-9;
      if (step >= steps - 1e-9) {
        step = 0;for (auto &ln : lane) ln.next = 0;
        if (!pp->loopRiff && ++repeat >= sec.repeats) {
          repeat = 0;++section;clockReset();
          if (section >= pp->sections()) { if (pp->loop) section = 0; else { stopAll(); ++endedCount; } }
          if (running && heldSection >= 0 && section == heldSection) sectionReached = true;   // (its sound waits)
        }
      }
      if (sectionReached) break;
      if (atBar) { barReached = true; break; }
    }
    // A beat ahead: the samples the next notes need, asked of the card now.
    const ArsRiff *rf = riffNow();
    if (rf && packs) {
      uint32_t beat = uint32_t(step / 4);
      if (beat != prefetchBeat) {
        prefetchBeat = beat;
        const double from1 = (beat + 1) * 4.0, to1 = from1 + 8;
        for (int t = 0; t < ArsonistTracks; ++t) {
          const ArsTrack &tr = pp->track[size_t(t)];
          // (a member on its own CLOCK: the part ahead of where it is)
          const double f = arsClockFactor(tr.clock), from = f == 1 ? from1 : lane[size_t(t)].cpos, to = f == 1 ? to1 : from + 8 * f + 4;
          if (tr.engine == AeDrums) {
            Drummer &dr = lane[size_t(t)].drums;dr.pf = &prefetch;dr.warmedN = 0;
            for (auto &x : rf->part[size_t(t)].notes) { if (x.start < from) continue; if (x.start >= to) break; dr.warm(x); }
            continue;
          }
          const ArsPack *pk = tr.engine == AeBass ? packs->bass.get() : (tr.engine == AeRhythm || tr.engine == AeLead) ? packs->guitar.get() : nullptr;
          if (!pk) continue;
          for (auto &x : rf->part[size_t(t)].notes) {
            if (x.start < from) continue;if (x.start >= to) break;
            int zi = pk->find(0, x.note + arsonistTuningShift(pp->tuning), x.vel, tr.engine == AeBass ? 1 : x.string + 1, 0);
            if (zi >= 0) prefetch.push(pk, &pk->zoneAt(zi), uint32_t(Rate));
          }
        }
      }
    }
  }
  // GRANULAR: GRANOLA's cloud over a live engine. Grains start at a jittered rate (no buzz at the grain rate), each
  // from POSITION seconds back (SPRAY scattering it), pitched by PITCH and now and then (HARMONY) by an interval of
  // the key, with its own place in the field and a window SHAPE morphs; each grain ends before what is being written.
  void cloud(const ArsTrack &tr, Lane &ln, GrainStore &st, int n) {
    float *ring = st.ring.data();
    if (ln.ringOf != &st) { ln.ringOf = &st; ln.grains = 0; ln.ringAt = 0; ln.toNext = 0; }
    for (int k = 0; k < n; ++k) { const int w = (ln.ringAt + k) % GrainRing; ring[w * 2] = ln.l[k]; ring[w * 2 + 1] = ln.r[k]; }
    const auto &v = ln.grainMod;   // (the GRAINS, as the LFOS move them)
    const float size = granolaSizeSeconds(v[AgrSize]), density = granolaDensityHz(v[AgrDensity]);
    const float norm = 1.15f / std::sqrt(std::max(1.f, size * density)), dry = v[AgrDry];
    auto urand = [&] { uint32_t &x = ln.grainRng; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return float(x >> 8) * (1.f / 16777216.f); };
    float outL[Chunk], outR[Chunk];
    for (int k = 0; k < n; ++k) { outL[k] = ln.l[k] * dry; outR[k] = ln.r[k] * dry; }
    const auto &W = grainWindows();
    if (running) {
      while (ln.toNext < n) {
        const int o = std::max(0, int(ln.toNext));
        ln.toNext += double(Rate) / density * (1 + .66 * (urand() - .5));
        if (ln.grains >= int(ln.grain.size())) continue;
        double semis = granolaPitchSemitones(v[AgrPitch]);
        if (v[AgrHarmony] > 0 && !st.harmony.empty() && urand() < v[AgrHarmony]) semis += st.harmony[size_t(uint32_t(urand() * 1e6f) % st.harmony.size())];
        const double ratio = std::pow(2.0, std::clamp(semis, -24.0, 24.0) / 12);
        const int length = std::max(16, int(size * Rate));
        const double span = length * ratio;
        // back from now (the frame being written at o): POSITION, SPRAY either way, never past the ring or into now
        double back = double(v[AgrPosition]) * ArsGrainSeconds * Rate + (urand() * 2 - 1) * granolaSpraySeconds(v[AgrSpray]) * 0.5 * Rate;
        back = std::clamp(back, span + 2, double(GrainRing) - 8);
        if (span + 2 > double(GrainRing) - 8) continue;
        Lane::Grain g;
        g.pos = std::fmod(double(ln.ringAt + o) - back + GrainRing * 4.0, double(GrainRing));g.inc = ratio;g.left = length;
        g.phase = -float(o);g.phaseInc = float(GrainTable) / float(length);
        const float shape = v[AgrShape];
        g.wa = shape < .5f ? W.hann.data() : W.tukey.data();g.wb = shape < .5f ? W.tukey.data() : W.struck.data();g.mix = shape < .5f ? shape * 2 : shape * 2 - 1;
        const float place = (urand() * 2 - 1) * ln.width, a = (place + 1) * 0.785398f;
        g.gl = std::min(1.f, std::cos(a) * 1.4142f) * norm;g.gr = std::min(1.f, std::sin(a) * 1.4142f) * norm;
        ln.grain[size_t(ln.grains++)] = g;
      }
    } else ln.toNext = std::min(ln.toNext, 0.0);
    ln.toNext -= n;
    for (int i = 0; i < ln.grains;) {
      Lane::Grain &g = ln.grain[size_t(i)];
      int f = 0;
      if (g.phase < 0) { f = int(-g.phase); g.phase = 0; }   // (starts within the chunk)
      for (; f < n && g.left > 0; ++f, --g.left) {
        const int i0 = int(g.pos), i1 = (i0 + 1) % GrainRing;const float fr = float(g.pos - i0);
        const float yl = ring[i0 * 2] + fr * (ring[i1 * 2] - ring[i0 * 2]), yr = ring[i0 * 2 + 1] + fr * (ring[i1 * 2 + 1] - ring[i0 * 2 + 1]);
        int wi = int(g.phase);const float wf = g.phase - float(wi);wi = std::min(wi, GrainTable);
        const float ea = g.wa[wi] + wf * (g.wa[wi + 1] - g.wa[wi]), eb = g.wb[wi] + wf * (g.wb[wi + 1] - g.wb[wi]), env = ea + g.mix * (eb - ea);
        outL[f] += yl * env * g.gl;outR[f] += yr * env * g.gr;
        g.pos += g.inc;if (g.pos >= GrainRing) g.pos -= GrainRing;
        g.phase += g.phaseInc;
      }
      if (g.left <= 0) { ln.grain[size_t(i)] = ln.grain[size_t(--ln.grains)]; continue; }
      ++i;
    }
    ln.ringAt = (ln.ringAt + n) % GrainRing;
    std::copy(outL, outL + n, ln.l);std::copy(outR, outR + n, ln.r);
  }
  // One member's sound over n frames into its lane (players or synth, rig, pedals, leveller). Touches only its own
  // lane and track build, so the members render side by side on the workers.
  // LFOS (build 163), on the callback's first chunk: the member's four LFOs (locked to the beats since the song
  // started, a division of the tempo each), the offsets through its matrix onto the destinations its engine has,
  // and the sound moved: the mix's values, the kit's ROOM and the cloud read by the lane; the rig set from a moved
  // patch; a synth's own parameters moved in its engine. Nothing allocates; an engine early-outs when nothing moved.
  void modulate(const ArsTrack &tr, Lane &ln, TrackBuild *tb) {
    const double dt = double(cbFrames) / Rate;
    bool any = false;
    for (int l = 0; l < ArsLfos; ++l) {
      static const GranolaLfo none{};
      const GranolaLfo &lfo = tr.lfoOff ? none : tr.lfo[size_t(l)];
      auto &seen = ln.lfoSeen[size_t(l)];
      if (lfo.shape != seen.shape || lfo.phase != seen.phase) { ln.held[size_t(l)] = ln.lfoRand(); ln.drift[size_t(l)] = 0; ln.driftTarget[size_t(l)] = ln.lfoRand(); }
      seen = lfo;
      if (lfo.shape == GLfoOff) { ln.lfoNow[size_t(l)] = 0; continue; }
      const double cycle = holosSyncBeats(tr.lfoDiv[size_t(l)]), before = ln.lfoPhase[size_t(l)];
      ln.lfoPhase[size_t(l)] = lfo.phase + lfoBase / cycle;
      if (std::floor(ln.lfoPhase[size_t(l)]) != std::floor(before)) { ln.held[size_t(l)] = ln.lfoRand(); ln.driftTarget[size_t(l)] = ln.lfoRand(); }
      const double hz = double(lfoTempo) / 60.0 / cycle;
      ln.drift[size_t(l)] += (ln.driftTarget[size_t(l)] - ln.drift[size_t(l)]) * float(std::min(1.0, hz * dt * 4));
      ln.lfoNow[size_t(l)] = granolaLfoValue(lfo.shape, ln.lfoPhase[size_t(l)], ln.held[size_t(l)], ln.drift[size_t(l)]);
      any = true;
    }
    ln.off.fill(0.f);
    if (any)
      for (int d = 0; d < ArsLfoDests; ++d) {
        float o = 0;bool routed = false;
        for (int l = 0; l < ArsLfos; ++l) if (const int a = tr.mod[size_t(d)][size_t(l)]) { o += ln.lfoNow[size_t(l)] * float(a) * .005f; routed = true; }
        if (routed && arsLfoDestValid(tr, d)) ln.off[size_t(d)] = o;
      }
    const auto &o = ln.off;
    auto c01 = [](float v) { return clampf(v, 0.f, 1.f); };
    ln.pan = clampf(tr.pan + o[AlPan] * 2, -1.f, 1.f);ln.width = c01(tr.width + o[AlWidth]);
    ln.delay = c01(tr.delay + o[AlDelay]);ln.reverb = c01(tr.reverb + o[AlReverb]);ln.room = c01(tr.room + o[AlRoom]);
    for (int k = 0; k < ArsGrains; ++k) ln.grainMod[size_t(k)] = tr.grain[size_t(k)];
    if (tr.granular) for (int k = 0; k <= AlGrDry - AlGrPosition; ++k) {   // (PITCH is never a destination)
      static const int G[] = {AgrPosition, AgrSize, AgrDensity, AgrSpray, AgrShape, AgrHarmony, AgrDry};
      ln.grainMod[size_t(G[k])] = c01(tr.grain[size_t(G[k])] + o[size_t(AlGrPosition + k)]);
    }
    if (!tb) return;
    // the rig: the amp's knobs, the cabinet's, each pedal's movable knobs (both guitarists' rigs alike)
    bool rigMoved = false;
    for (int d = AlAmpGain; d <= AlPedal6; ++d) rigMoved |= o[size_t(d)] != 0;
    if (rigMoved || ln.rigModulated) {
      RigPatch p = tr.rig;
      if (rigMoved) {
        static const int Amp[] = {RkGain, RkDrive, RkBass, RkMiddle, RkTreble, RkPresence};
        for (int k = 0; k < 6; ++k) p.ampKnob[size_t(Amp[k])] = c01(p.ampKnob[size_t(Amp[k])] + o[size_t(AlAmpGain + k)]);
        p.cabMix = c01(p.cabMix + o[AlCabMix]);p.lowCut = c01(p.lowCut + o[AlLowCut]);p.highCut = c01(p.highCut + o[AlHighCut]);
        for (int k = 0; k < RigPedals; ++k) {
          const float m = o[size_t(AlPedal1 + k)];
          if (m == 0) continue;
          RigPedal &pd = p.pedal[size_t(k)];const uint8_t movable = arsPedalMovable(pd.kind);
          for (int j = 0; j < RigKnobs; ++j) if (movable >> j & 1) pd.knob[size_t(j)] = c01(pd.knob[size_t(j)] + m);
        }
      }
      for (int k = 0; k < 2; ++k) {
        Rig *rg = tb->rig[size_t(k)].get();
        if (!rg || rg->structural(p) || (rg == ln.rigFor[size_t(k)] && p == ln.rigPatch)) continue;
        rg->set(p);ln.rigFor[size_t(k)] = rg;
      }
      ln.rigPatch = p;ln.rigModulated = rigMoved;
      if (!rigMoved) ln.rigFor = {};   // (back on the patch: adopt() sets it again from now on)
    }
    // a synth's own sound, from the parameters it was made with (never the pitch)
    if (tr.engine == AeHive && tb->hive) {
      static const int P[] = {GsyFeedback, GsyModA, GsyModB, GsyModDecay, GsyXY, GsyWave, GsyAnimate, GsyNoise, GsyBlend,
                              GsyCutoff, GsyResonance, GsyFilterEnv, GsyDecay, GsyRelease, GsyDrive};
      static_assert(sizeof P / sizeof *P == AlHvDrive - AlHvFeedback + 1, "HIVE's destinations");
      int16_t v[GranolaSynthParams] = {};
      for (int k = 0; k <= AlHvDrive - AlHvFeedback; ++k) if (const float m = o[size_t(AlHvFeedback + k)]) {
        const granola_synth_param *info = granola_synth_param_info(P[k]);
        v[P[k]] = int16_t(std::lround(m * float(info->hi - info->lo)));
      }
      granola_hybrid_modulate(tb->hive.get(), v);
    }
    if (tr.engine == AeObrador && tb->obrador) {
      static_assert(AlObDrive - AlObCutoff + 1 == GranolaObradorDests, "OBRADOR's destinations");
      granola_engine_modulate_obrador(tb->obrador.get(), &o[AlObCutoff]);
    }
    if (tr.engine == AeVap && tb->vap) {
      static_assert(AlVpNoise - AlVpCutoff + 1 == ArsVapDests, "VAP's destinations");
      arsVapModulate(tb->vap.get(), &o[AlVpCutoff]);
    }
  }
  void renderTrack(int t, int n) {
      const ArsTrack &tr = pp->track[size_t(t)];
      Lane &ln = lane[size_t(t)];
      TrackBuild *tb = bank ? &bank->t[size_t(t)] : nullptr;
      if (chunkAt == 0) modulate(tr, ln, tb);
      std::fill(ln.l, ln.l + n, 0.f);std::fill(ln.r, ln.r + n, 0.f);
      float spread = 0;   // the stereo place of a mono source: 0 centre
      switch (tr.engine) {
        case AeRhythm: case AeLead: case AeBass: {
          ln.a.render(n);
          Rig *ra = tb ? tb->rig[0].get() : nullptr, *rb = tb ? tb->rig[1].get() : nullptr;
          if (ra) ra->process(ln.a.buf, ln.a.buf, n);
          if (tr.doubled && tr.engine != AeBass) {
            ln.b.render(n);
            if (rb) rb->process(ln.b.buf, ln.b.buf, n);
            float w = ln.width * 0.95f;
            for (int k = 0; k < n; ++k) { ln.l[k] = ln.a.buf[k] * (0.5f + 0.5f * w) + ln.b.buf[k] * (0.5f - 0.5f * w); ln.r[k] = ln.b.buf[k] * (0.5f + 0.5f * w) + ln.a.buf[k] * (0.5f - 0.5f * w); }
          } else { for (int k = 0; k < n; ++k) ln.l[k] = ln.r[k] = ln.a.buf[k] * 0.75f; }
          break;
        }
        case AeDrums:
          ln.drums.render(n, ln.room); std::copy(ln.drums.l, ln.drums.l + n, ln.l); std::copy(ln.drums.r, ln.drums.r + n, ln.r);
          break;
        case AeFmDrums:
          if (tb && tb->fm) ln.synth(tb->fm.get(), n, [&] { arsFmKitBlock(tb->fm.get(), ln.eng); });
          break;
        case AeVap:
          if (tb && tb->vap) ln.synth(tb->vap.get(), n, [&] { arsVapBlock(tb->vap.get(), ln.eng); });
          break;
        case AeOrchestra: ln.orch.render(n); std::copy(ln.orch.l, ln.orch.l + n, ln.l); std::copy(ln.orch.r, ln.orch.r + n, ln.r); break;
        case AeObrador:
          if (tb && tb->obrador) ln.synth(tb->obrador.get(), n, [&] { granola_engine_block(tb->obrador.get(), ln.eng); });
          break;
        case AeHive:
          if (tb && tb->hive) { ln.synth(tb->hive.get(), n, [&] { granola_hybrid_block(tb->hive.get(), ln.hive); for (int k = 0; k < Chunk; ++k) ln.eng[k * 2] = ln.eng[k * 2 + 1] = ln.hive[k] * 0.7f; }); spread = 0; }
          break;
        default: break;
      }
      (void)spread;
      // GRANULAR: what the engine played goes into the ring; what is heard is the cloud read from it (and DRY).
      if ((tr.engine == AeObrador || tr.engine == AeHive) && tr.granular && tb && tb->grains) cloud(tr, ln, *tb->grains, n);
      // A synth through its pedals (summed to mono and back: the pedals are mono).
      if ((tr.engine == AeObrador || tr.engine == AeHive || tr.engine == AeVap) && tb && tb->rig[0] && rigActive(tr)) {
        for (int k = 0; k < n; ++k) ln.mono[k] = 0.5f * (ln.l[k] + ln.r[k]);
        tb->rig[0]->process(ln.mono, ln.mono, n);
        for (int k = 0; k < n; ++k) ln.l[k] = ln.r[k] = ln.mono[k];
      }
      // Every member brought to its place in the mix (the loudness it plays at, RMS, at LEVEL 75%): the guitars a
      // wall, the drums beside them, the bass under, the keys and the choir behind.
      static const float Place[ArsonistEngines] = {0.089f, 0.098f, 0.075f, 0.11f, 0.087f, 0.087f, 0.067f, 0.085f, 0.10f, 0.f};
      const void *voice = tb ? (tb->vap ? (const void *)tb->vap.get() : tb->fm ? (const void *)tb->fm.get() : (const void *)tb->obrador.get()) : nullptr;
      ln.level(tr, tb ? tb->rig[0].get() : nullptr, voice, tb ? (const void *)tb->hive.get() : nullptr,
               Place[std::clamp(tr.engine, 0, ArsonistEngines - 1)], n);
      if (sinceStop >= 0 && (tr.engine == AeObrador || tr.engine == AeHive || tr.engine == AeVap)) {
        const float t0 = float(sinceStop) / Rate - StopHold, t1 = t0 + float(n) / Rate;
        const float g0 = std::clamp(1 - t0 / StopFade, 0.f, 1.f), g1 = std::clamp(1 - t1 / StopFade, 0.f, 1.f);
        if (g0 < 1) for (int k = 0; k < n; ++k) { const float g = g0 + (g1 - g0) * float(k + 1) / float(n); ln.l[k] *= g; ln.r[k] *= g; }
      }
  }
  DjPartFilter dj;   // (the Brick Pro's DJ filter, locked to a member)
  void renderChunk(float *out, int n, int at) {
    if (barReached || sectionReached || (waitBar && !running)) swapAtBar();
    advance(n);
    std::fill(out, out + n * 2, 0.f);
    std::fill(delayBus, delayBus + n * 2, 0.f);std::fill(reverbBus, reverbBus + n * 2, 0.f);
    chunkAt = at;runTracks(n);
    if (sinceStop >= 0) sinceStop += n;   // (read by the members while they ran: moved on only here)
    askMissing();
    // The Brick Pro's DJ filter locked to a member: on its sound, before its PAN and sends.
    if (!hosted) { const int t = dj.follow(DjTarget::Arsonist); if (t >= 0 && t < ArsonistTracks) dj.f.process(lane[size_t(t)].l, lane[size_t(t)].r, n, dj.value(), Rate); }
    for (int t = 0; t < ArsonistTracks; ++t) {
      const ArsTrack &tr = pp->track[size_t(t)];
      Lane &ln = lane[size_t(t)];
      float lv = tr.level * tr.level * (1 / 0.5625f) * (hosted ? hostGain[size_t(t)] : 1.f);
      // (PAN and the sends as the LFOS move them, eased a chunk at a time)
      if (!ln.mixSeen) { ln.panNow = ln.pan; ln.delayNow = ln.delay; ln.reverbNow = ln.reverb; ln.mixSeen = true; }
      ln.panNow += (ln.pan - ln.panNow) * .4f;ln.delayNow += (ln.delay - ln.delayNow) * .4f;ln.reverbNow += (ln.reverb - ln.reverbNow) * .4f;
      if (std::fabs(ln.pan - ln.panNow) < 1e-4f) ln.panNow = ln.pan;
      if (std::fabs(ln.delay - ln.delayNow) < 1e-4f) ln.delayNow = ln.delay;
      if (std::fabs(ln.reverb - ln.reverbNow) < 1e-4f) ln.reverbNow = ln.reverb;
      const float pan = ln.panNow, dsend = ln.delayNow, rsend = ln.reverbNow;
      float pl = std::sqrt(0.5f * (1 - pan)) * 1.4142f, pr = std::sqrt(0.5f * (1 + pan)) * 1.4142f;
      float peak = 0;
      for (int k = 0; k < n; ++k) {
        float L = ln.l[k] * lv * pl, R = ln.r[k] * lv * pr;
        out[k * 2] += L;out[k * 2 + 1] += R;
        delayBus[k * 2] += L * dsend;delayBus[k * 2 + 1] += R * dsend;
        reverbBus[k * 2] += L * rsend;reverbBus[k * 2 + 1] += R * rsend;
        stem[t][(at + k) * 2] = L;stem[t][(at + k) * 2 + 1] = R;
        peak = std::max(peak, std::max(std::fabs(L), std::fabs(R)));
      }
      ln.meter = std::max(peak, ln.meter * 0.97f);
    }
    if (hosted) {   // (the host mixes the members, their sends and its own master)
      for (int k = 0; k < n * 2; ++k) { hostDelay[at * 2 + k] = delayBus[k]; hostReverb[at * 2 + k] = reverbBus[k]; }
      return;
    }
    // The master: a low cut, the compressor, the DELAY and REVERB returns (their LEVELs), the limiter.
    const float hp = std::exp(-6.2831853f * 28.f / Rate);
    for (int k = 0; k < n; ++k) {
      float L = out[k * 2], R = out[k * 2 + 1];
      hpL = hp * (hpL + L - hpXL);hpXL = L;hpR = hp * (hpR + R - hpXR);hpXR = R;
      out[k * 2] = hpL;out[k * 2 + 1] = hpR;
    }
    const McUnits units(pp->fx.comp(), pp->fx.compOn, float(Rate));
    const float dLevel = pp->fx.delayLevel * 0.01f * 2.4f, rLevel = pp->fx.reverbLevel * 0.01f;
    // (no member sending, and the returns long rung out: the DELAY and REVERB rest, the CPU kept for the band)
    bool sending = false;for (const auto &ln : lane) sending |= ln.delayNow > 0 || ln.reverbNow > 0;
    busQuiet = sending ? 0 : busQuiet + n;
    const bool buses_ = busQuiet < int64_t(Rate) * 30;
    float compGain[Chunk], dRet[Chunk * 2], rRet[Chunk * 2];
    for (int k = 0; k < n; ++k) {
      const float g = compressor.gain(std::max(std::fabs(out[k * 2]), std::fabs(out[k * 2 + 1])), units);
      float dl = 0, dr = 0, rl = 0, rr = 0;
      if (buses_) {
        buses.delay(delayBus[k * 2] * 0.7f, delayBus[k * 2 + 1] * 0.7f, dl, dr);
        buses.reverb(reverbBus[k * 2] * 0.7f, reverbBus[k * 2 + 1] * 0.7f, rl, rr);
      }
      out[k * 2] = out[k * 2] * g + dl * dLevel + rl * rLevel;out[k * 2 + 1] = out[k * 2 + 1] * g + dr * dLevel + rr * rLevel;
      compGain[k] = g;dRet[k * 2] = dl * dLevel;dRet[k * 2 + 1] = dr * dLevel;rRet[k * 2] = rl * rLevel;rRet[k * 2 + 1] = rr * rLevel;
    }
    float master = pp->master * pp->master * 0.9f;
    if (spreads) {   // SPEAKERS: each member on its OUT with its share of the DELAY and REVERB (speakers.hpp), each channel limited
      const float *ln[ArsonistTracks];float dSent[ArsonistTracks], rSent[ArsonistTracks];uint8_t outs[ArsonistTracks];
      for (int t = 0; t < ArsonistTracks; ++t) {
        ln[t] = stem[t] + at * 2;outs[t] = pp->track[size_t(t)].out;
        dSent[t] = SpeakerTracks::sent(ln[t], n, lane[size_t(t)].delayNow);rSent[t] = SpeakerTracks::sent(ln[t], n, lane[size_t(t)].reverbNow);
      }
      for (int k = 0; k < n * 2; ++k) { dRet[k] *= master;rRet[k] *= master; }
      SpeakerTracks::Block b;
      b.frames = n;b.tracks = ArsonistTracks;b.lane = ln;b.gain = master;b.dry = compGain;b.delay = dRet;b.reverb = rRet;
      b.delaySent = dSent;b.reverbSent = rSent;b.out = outs;b.delayTail = granolaDelayTail(pp->fx);b.reverbTail = granolaReverbTail(pp->fx);
      spread.mix(b, chans + at * SpeakerChannels, present);
    }
    for (int k = 0; k < n; ++k) {
      float L = out[k * 2] * master, R = out[k * 2 + 1] * master;
      float pk = std::max(std::fabs(L), std::fabs(R));
      float need = pk * limitGain > 0.89f ? 0.89f / pk : 1.f;
      if (need < limitGain) limitGain = need; else limitGain += (1 - limitGain) * 0.00012f;
      L *= limitGain;R *= limitGain;
      out[k * 2] = std::isfinite(L) ? clampf(L, -0.98f, 0.98f) : 0.f;out[k * 2 + 1] = std::isfinite(R) ? clampf(R, -0.98f, 0.98f) : 0.f;
    }
  }
  void render(float *out, int frames) {
    adopt();
    const double c0 = now();prof = ArsonistProfile{};prof.starved = starvedCount;prof.fired = firedCount;
    { std::array<float, ArsonistTracks> last{};for (int t = 0; t < ArsonistTracks; ++t) last[size_t(t)] = trackTime[size_t(t)].load(std::memory_order_relaxed);
      std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return last[size_t(a)] > last[size_t(b)]; }); }
    for (auto &x : trackTime) x.store(0, std::memory_order_relaxed);
    if (const ArsRiff *rf = riffNow()) lfoTempo = float(rf->tempo);
    lfoBase = lfoBeats;cbFrames = frames;
    lfoBeats += double(frames) * lfoTempo / (60.0 * Rate);
    if (lfoBeats >= 48 * 1000) lfoBeats = std::fmod(lfoBeats, 48.0);   // (every division's cycle divides 48 beats)
    inCallback.store(true, std::memory_order_release);
    { std::lock_guard<std::mutex> lock(wakeMutex); ++callbacks; }
    wake.notify_all();
    for (int at = 0; at < frames; at += Chunk) renderChunk(out + at * 2, std::min(Chunk, frames - at), at);
    inCallback.store(false, std::memory_order_release);
    prof.total = now() - c0;
    for (int t = 0; t < ArsonistTracks; ++t) prof.track[size_t(t)] = trackTime[size_t(t)].load(std::memory_order_relaxed);
    if (auto *rec = hosted ? nullptr : recorder.load(std::memory_order_acquire)) {
      const float *stems[StudioStemSlots]{};
      if (rec->armed()) for (int t = 0; t < ArsonistTracks; ++t) stems[t] = stem[t];
      rec->block(out, frames, stems, running);
    }
    if (reportMutex.try_lock()) {
      repSection = running ? section : -1;repRepeat = repeat;repStep = step;repPlaying = running;repEnded = endedCount;repCue = seenCue;
      for (int t = 0; t < ArsonistTracks; ++t) {
        repMeter[size_t(t)] = lane[size_t(t)].meter;repStrings[size_t(t)] = lane[size_t(t)].a.strings;repFrets[size_t(t)] = lane[size_t(t)].a.frets;
        repGate[size_t(t)] = bank && bank->t[size_t(t)].rig[0] ? bank->t[size_t(t)].rig[0]->gateOpen() : 1.f;
        repLfo[size_t(t)] = lane[size_t(t)].lfoNow;
      }
      reportMutex.unlock();
    }
  }
};

// The bank for a state: what can be kept from the last, the rest built here (the UI thread).
static std::shared_ptr<Bank> build(const ArsonistState &s, const std::shared_ptr<Bank> &old) {
  auto b = std::make_shared<Bank>();
  for (int t = 0; t < ArsonistTracks; ++t) {
    const ArsTrack &tr = s.track[size_t(t)];
    TrackBuild &nb = b->t[size_t(t)];
    if (old) nb = old->t[size_t(t)];
    if (usesRig(tr.engine)) {
      for (int k = 0; k < 2; ++k) {
        if (k == 1 && (!tr.doubled || tr.engine == AeBass)) continue;
        if (!nb.rig[size_t(k)] || rigStructural(nb.rigBuilt[size_t(k)], tr.rig)) { auto r = std::make_shared<Rig>(); r->set(tr.rig); nb.rig[size_t(k)] = r; nb.rigBuilt[size_t(k)] = tr.rig; }
      }
    } else nb.rig = {};
    bool obr = tr.engine == AeObrador, hv = tr.engine == AeHive, vp = tr.engine == AeVap;
    if (!obr) nb.obrador.reset();
    if (!hv) nb.hive.reset();
    if ((obr || hv) && tr.granular) {
      (void)grainWindows();   // (built here, never on the audio thread)
      if (!nb.grains) { nb.grains = std::make_shared<GrainStore>(); nb.grainScale = -1; }
      if (nb.grainScale != s.keyScale) { auto g = std::make_shared<GrainStore>(*nb.grains); g->harmony = granolaHarmonyIntervals(s.keyScale); nb.grains = g; nb.grainScale = s.keyScale; }
    } else nb.grains.reset();
    if (!vp) nb.vap.reset();
    // FM DRUMS: the machine's kit, drawn from the track's synth seed
    if (tr.engine == AeFmDrums) { if (!nb.fm || nb.fmSeed != tr.synthSeed) { nb.fm = std::shared_ptr<ArsFmKit>(arsFmKitNew(tr.synthSeed), FmFree{}); nb.fmSeed = tr.synthSeed; } }
    else nb.fm.reset();
    if ((obr || hv || vp) && (nb.synthEngine != tr.engine || nb.synthRecipe != tr.recipe || nb.synthSeed != tr.synthSeed || (obr && !nb.obrador) || (hv && !nb.hive) || (vp && !nb.vap))) {
      if (vp) nb.vap = std::shared_ptr<ArsVap>(arsVapNew(tr.recipe, tr.synthSeed), VapFree{});
      else if (obr) nb.obrador = std::shared_ptr<granola_engine>(granola_engine_new(GranolaEngineObrador, tr.recipe, tr.synthSeed, 48), EngineFree{});
      else {
        int16_t values[GranolaSynthParams];granola_synth_draw(tr.recipe, tr.synthSeed, values);
        nb.hive = std::shared_ptr<granola_hybrid>(granola_hybrid_new(tr.recipe, tr.synthSeed, values, 48), HybridFree{});
      }
      nb.synthEngine = tr.engine;nb.synthRecipe = tr.recipe;nb.synthSeed = tr.synthSeed;
    }
  }
  return b;
}

ArsonistAudio::ArsonistAudio() : impl(std::make_unique<Impl>()) {}
ArsonistAudio::~ArsonistAudio() = default;
void ArsonistAudio::rest() { enabled.store(false);impl.reset(); }
void ArsonistAudio::wake() { if (impl) return;impl = std::make_unique<Impl>();impl->recorder.store(recorder); }
void ArsonistAudio::activate(bool on) { enabled.store(on, std::memory_order_release); }
void ArsonistAudio::setPacks(std::shared_ptr<ArsonistPacks> p) {
  if (!impl) return;
  if (!p) p = std::make_shared<ArsonistPacks>();
  std::shared_ptr<ArsonistPacks> old;
  std::lock_guard<std::mutex> lock(impl->pendingMutex);
  old = std::move(impl->pendingPacks);   // (released here, on this thread, when the lock is let go)
  impl->pendingPacks = std::move(p);impl->packsFresh = true;
}
void ArsonistAudio::submit(const ArsonistState &s) {
  // Built here (this thread): the rigs a structural change needs, the synths; the state copied whole.
  auto b = build(s, impl->lastBuilt);
  impl->lastBuilt = b;
  auto state = std::make_shared<const ArsonistState>(s);
  std::shared_ptr<const ArsonistState> oldState;std::shared_ptr<Bank> oldBank;
  {
    std::lock_guard<std::mutex> lock(impl->pendingMutex);
    oldState = std::move(impl->pending);oldBank = std::move(impl->pendingBank);   // the audio's leftovers, freed below
    impl->pending = std::move(state);impl->pendingBank = std::move(b);impl->fresh = true;
  }
}
void ArsonistAudio::report(ArsonistState &s) {
  std::lock_guard<std::mutex> lock(impl->reportMutex);
  s.nowSection = impl->repSection;s.nowRepeat = impl->repRepeat;s.nowStep = impl->repStep;s.ended = impl->repEnded;s.cueSeen = impl->repCue;
  s.meter = impl->repMeter;s.strings = impl->repStrings;s.frets = impl->repFrets;s.gate = impl->repGate;s.lfoNow = impl->repLfo;
}
bool ArsonistAudio::render(float *out, int frames, float *chans) {
  impl->hosted = false;impl->hostHeld = 0;
  auto &m = *impl;
  m.present = speakerPresent();m.chans = chans;
  m.spreads = false;
  if (chans && m.pp) { uint8_t outs[ArsonistTracks];for (int t = 0; t < ArsonistTracks; ++t) outs[t] = m.pp->track[size_t(t)].out;m.spreads = SpeakerTracks::spreads(outs, ArsonistTracks, m.present); }
  m.render(out, frames);
  return m.spreads;
}
void ArsonistAudio::sendLevels(float *delay, float *reverb) { for (int t = 0; t < ArsonistTracks; ++t) { delay[t] = impl->lane[size_t(t)].delayNow;reverb[t] = impl->lane[size_t(t)].reverbNow; } }
void ArsonistAudio::hold(uint32_t mask) { impl->hostHeld = mask; }
void ArsonistAudio::trim(const float *gain) { for (int t = 0; t < ArsonistTracks; ++t) impl->hostGain[size_t(t)] = gain[t]; }
// PARLIAMENT: the members' placed lanes (LEVEL and PAN), no master; their sends for the host (sends()).
void ArsonistAudio::tracks(float (*lanes)[512], int frames) {
  frames = std::min(frames, 256);
  float scratch[512];
  impl->hosted = true;impl->render(scratch, frames);
  for (int t = 0; t < ArsonistTracks; ++t) std::copy(impl->stem[t], impl->stem[t] + frames * 2, lanes[t]);
}
void ArsonistAudio::sends(float *delay, float *reverb, int frames) {
  for (int i = 0; i < std::min(frames, 256) * 2; ++i) { delay[i] += impl->hostDelay[i]; reverb[i] += impl->hostReverb[i]; }
}
bool ArsonistAudio::running() const { return impl->running; }
ArsonistProfile ArsonistAudio::profile() const { return impl->prof; }
void ArsonistAudio::setRecorder(StudioRecorder *r) { recorder = r;if (impl) impl->recorder.store(r, std::memory_order_release); }

std::string arsonistPackDir() {
  if (const char *e = std::getenv("ARSONIST_PACKS")) return e;
  // The Brick's card is mounted on demand (as STUDIO does): mounted here if it is not yet.
  std::error_code ec;
  if (std::filesystem::exists("/dev/mmcblk1p1", ec)) {
    std::string status, root = studioCardRoot("", status);
    if (!root.empty()) return root + "/AMALTHEA/ARSONIST";
  }
  return "/mnt/SDCARD/AMALTHEA/ARSONIST";
}
std::shared_ptr<ArsonistPacks> arsonistLoadPacks(const std::string &dir) {
  auto p = std::make_shared<ArsonistPacks>();
  auto load = [&](const char *name, std::shared_ptr<ArsPack> &into) {
    auto pk = std::make_shared<ArsPack>();std::string why;
    if (pk->open(dir + "/" + name + ".arsn", why)) { pk->lockHeads(2048); into = pk; }
    else p->missing += std::string(p->missing.empty() ? "" : " ") + name;
  };
  load("guitar", p->guitar);load("bass", p->bass);
  load("crocell", p->kit[0]);load("naked", p->kit[1]);load("muldjord", p->kit[2]);
  load("choir", p->choir);load("strings", p->strings);load("organ", p->organ);load("brass", p->brass);
  return p;
}

void arsonistFeed(ArsonistAudio &a, const ArsonistState &s, ArsonistFeed &f) {
  if (!arsManualSong(s)) {
    if (s.revision != f.revision || f.manual) { f = ArsonistFeed{}; f.revision = s.revision; a.submit(s); }
    return;
  }
  const int n = s.planSections();
  int at, held;
  if (!s.playing) { at = std::clamp(s.cueSection, 0, n - 1); held = -1; }
  else if (s.cue != f.cue || s.cueSeen != s.cue || s.nowSection < 0) { at = std::clamp(s.cueSection, 0, n - 1); held = -1; }   // (the cue: until the audio is there)
  else {
    const int now = std::clamp(s.nowSection, 0, n - 1);
    at = now + 1 < n ? now + 1 : s.loop ? 0 : now;held = at == now ? -1 : at;
  }
  if (s.revision == f.revision && at == f.sentFor && held == f.sentHeld && s.cue == f.cue) return;
  f.revision = s.revision;f.sentFor = at;f.sentHeld = held;f.cue = s.cue;f.manual = true;
  a.submit(arsPerformance(s, at, held));
}

void arsonistRenderOffline(const ArsonistState &s, std::shared_ptr<ArsonistPacks> packs, double seconds, std::vector<float> &stereo) {
  ArsonistAudio a;
  a.setPacks(std::move(packs));
  ArsonistState st = s;st.playing = false;
  a.submit(st);
  std::vector<float> block(512);
  a.render(block.data(), 256);   // adopts the stopped state
  st.playing = true;a.submit(st);
  stereo.clear();
  const size_t total = size_t(seconds * Rate);
  while (stereo.size() / 2 < total) {
    a.render(block.data(), 256);
    stereo.insert(stereo.end(), block.begin(), block.end());
    if (!a.running() && stereo.size() > 44100 * 2) break;
  }
}
} // namespace amalthea
