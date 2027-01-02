// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's engine (seance_engine.hpp).
#include "seance_engine.hpp"
#include "attic_fft.hpp"
#include "biofield_reverb.hpp"
#include "core.hpp"
#include "fireflies_sound.hpp"
#include "granola_ballsy.hpp"
#include "granola_dsp.hpp"
#include "seance_voice.hpp"
#include "universe_dsp.hpp"
#include "vault_fizmo.hpp"
#include "vault_jd990.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Pi = 3.14159265f; constexpr int Sr = 44100, Block = 64, HoldRing = 1 << 17;
struct Rnd { uint32_t s = 1; float u() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return float(s >> 8) / 16777216.f; } float u(float a, float b) { return a + (b - a) * u(); } int below(int n) { return n < 2 ? 0 : std::min(n - 1, int(u() * float(n))); } };
float lin(float db) { return std::pow(10.f, db / 20); }
struct Svf { float a = 0, b = 0; };
struct Tone { float g = 0, k = 1.414f, d = 1; void set(float hz) { g = std::tan(Pi * std::clamp(hz, 15.f, 19000.f) / Sr); d = 1 / (1 + g * (g + k)); } float low(Svf &s, float x) const { const float v3 = x - s.b, v1 = d * (s.a + g * v3), v2 = s.b + g * v1; s.a = 2 * v1 - s.a; s.b = 2 * v2 - s.b; return v2; } float high(Svf &s, float x) const { const float v3 = x - s.b, v1 = d * (s.a + g * v3), v2 = s.b + g * v1; s.a = 2 * v1 - s.a; s.b = 2 * v2 - s.b; return x - k * v1 - v2; } };
const float *bell() { static const std::vector<float> w = [] { std::vector<float> v(1026); for (int i = 0; i < 1026; ++i) v[size_t(i)] = .5f - .5f * std::cos(2 * Pi * float(i) / 1024); v[1024] = v[1025] = 0; return v; }(); return w.data(); }
// a frame of a recording, between two: linear, 0 outside it
inline void frameAt(const SeanceSound &s, double at, float &l, float &r) { const int i = int(at); if (at < 0 || i + 1 >= s.frames) { l = r = 0; return; } const float f = float(at - i); const int16_t *p = s.pcm.data() + size_t(i) * 2; l = (float(p[0]) + (float(p[2]) - float(p[0])) * f) * (1.f / 32768); r = (float(p[1]) + (float(p[3]) - float(p[1])) * f) * (1.f / 32768); }
inline void heardAt(const SeanceCast::Player &s, double at, float &l, float &r) { const int64_t i = int64_t(at); const float f = float(at - double(i)); auto g = [&](int64_t k, int c) { return float(s.heard[size_t((k % SeanceHeardFrames + SeanceHeardFrames) % SeanceHeardFrames) * 2 + size_t(c)].load(std::memory_order_relaxed)); }; if (i < 0) { l = r = 0; return; } l = (g(i, 0) * (1 - f) + g(i + 1, 0) * f) * (1.f / 32768); r = (g(i, 1) * (1 - f) + g(i + 1, 1) * f) * (1.f / 32768); }
}
SeanceCast::Player::Player() : heard(size_t(SeanceHeardFrames) * 2) { for (auto &h : heard) h.store(0, std::memory_order_relaxed); }
SeanceCast::Player::~Player() = default;
void SeanceCast::Player::note(int frames, int key, int velocity) {
  if (synth) { synth->note(0, frames, key, velocity); return; } if (pulse.empty()) return;
  PulseHit h; h.hz = 440 * std::exp2(float(key - 69) / 12); const float s = float(frames) / Sr; h.open = pulseTimbre(longest).attack > .05f ? .56f : std::clamp(.2f + .14f * s, .2f, .56f); h.agree = .5f; h.strength = float(velocity) / 110; pulse[size_t(turn++) % pulse.size()]->strike(h);   // (under .6 a stroke dies away by itself)
}
void SeanceCast::Player::release() { if (synth) synth->release(); for (auto &p : pulse) p->rest(); }
void SeanceCast::Player::sound(float *x, int n) {
  if (synth) { synth->render(x, n); return; } if (universe) { universe->render(x, n); return; }
  for (int i = 0; i < n; ++i) { if (!spare) { float l[PulseBlock], r[PulseBlock]; std::fill(left, left + PulseBlock, 0.f); std::fill(right, right + PulseBlock, 0.f); for (auto &p : pulse) if (p->render(l, r)) for (int k = 0; k < PulseBlock; ++k) { left[k] += l[k]; right[k] += r[k]; } spare = PulseBlock; } const int k = PulseBlock - spare--; x[i * 2] = left[k]; x[i * 2 + 1] = right[k]; }
}
// one chord for the piece: the key's root and four more of its notes. Engines play it, and every recording that has a pitch is brought onto it, by three semitones at most
uint16_t seanceChord(uint32_t seed, int scale) { const uint16_t mask = scaleMask(scale); Rnd d{(seed * 2654435761u) | 1u}; for (int k = 0; k < 8; ++k) d.u(); std::vector<int> n; for (int k = 1; k < 12; ++k) if (mask >> k & 1) n.push_back(k); uint16_t c = 1; for (int k = 0; k < 4 && !n.empty(); ++k) { const int at = d.below(int(n.size())); c |= uint16_t(1u << n[size_t(at)]); n.erase(n.begin() + at); } return c; }
void SeanceScore::bring(SeanceOwns o) { own = std::move(o); there = std::vector<std::atomic<const SeanceSound *>>(own.size()); for (auto &t : there) t.store(nullptr, std::memory_order_relaxed); early.assign(own.size(), 0); int n = 0; for (const auto &e : events) if (e.at < SeanceEarly) for (int k : {e.sound, e.voice == KvRing ? e.other : 0}) if (k >= SeanceMadeFrom && k - SeanceMadeFrom < int(own.size()) && !early[size_t(k - SeanceMadeFrom)]) { early[size_t(k - SeanceMadeFrom)] = 1; ++n; } firstLeft = n; }
void SeanceScore::make(int k) const { if (there[size_t(k)].load()) return; there[size_t(k)].store(own[size_t(k)]->get().get(), std::memory_order_release); if (early[size_t(k)]) firstLeft.fetch_sub(1, std::memory_order_acq_rel); }
std::vector<int> SeanceScore::wanted() const { std::vector<int> v; std::vector<char> had(own.size(), 0); auto add = [&](int k) { k -= SeanceMadeFrom; if (k >= 0 && k < int(own.size()) && !had[size_t(k)]) { had[size_t(k)] = 1; v.push_back(k); } }; for (const auto &e : events) { add(e.sound); if (e.voice == KvRing) add(e.other); } return v; }
std::shared_ptr<SeanceCast> SeanceCast::make(const SeancePlan &p, int root, int scale, const std::vector<std::shared_ptr<const SeanceSound>> &sounds) {
  static_assert(PulseBlock == 32, "a Player's spare block"); auto c = std::make_shared<SeanceCast>(); c->sound = sounds; c->root = root; c->scale = scale; c->chord = seanceChord(p.seed, scale);
  auto in = [&](int key) { return c->chord >> (((key - root) % 12 + 12) % 12) & 1; };
  for (const auto &q : sounds) { float by = 1; if (q && q->pitch > 20) { const float at = 69 + 12 * std::log2(q->pitch / 440); float near = 99; for (int n = int(at) - 6; n <= int(at) + 7; ++n) if (in(n) && std::fabs(float(n) - at) < std::fabs(near)) near = float(n) - at; if (std::fabs(near) <= 3) by = std::exp2(near / 12); } c->tune.push_back(by); }
  for (const auto &e : p.engines) {
    auto q = std::make_unique<Player>(); q->kind = e.kind; q->name = seanceWord(seanceEngineName(e)); int high = 127;
    if (e.kind == KkSynth) {
      GranolaTrackState t; t.synth = true; const int metal = granolaEngines(); const auto still = e.engine == seanceLuna() || e.engine == seanceSteam() ? seance_make::voiceMade(e, -1, e.seed) : seance_make::Voice{}; if (still.synth) t.syn = *still.synth; else if (e.engine >= metal) { granolaTakeSynth(t, 1); granolaDrawSynthSound(t.syn, -1, e.seed); } else granolaTakeEngine(t, e.engine, e.seed);
      for (const int m : {int(VmFizmo), int(VmJd990)}) if (e.engine == GranolaSynthChoices + m) { auto beats = [&] { return std::string(vaultRecipeFamily(m, t.syn.recipe)) == "RHYTHM" || std::string(vaultRecipeNameOf(m, t.syn.recipe)).find("RHYTHM") != std::string::npos; }; for (uint32_t k = 1; k < 40 && t.syn.tone && beats(); ++k) granolaDrawSynthSound(t.syn, -1, (e.seed + k * 2654435761u) | 1u); }   // (nothing here keeps time)
      if (!p.voices.empty()) if (const auto v = seance_make::voiceOf(e, seance_make::VkPitched)) t.syn = *v.synth;   // (from build 287: one that has been listened to)
      q->name = seanceWord(seanceEngineName(e)); q->recipe = seanceWord(granolaSynthRecipeName(t.syn)); q->synth = GranolaInstrument::make(t.syn, root, 1); q->low = std::clamp(48 + root + 12 * granolaSynthOctave(t.syn), 24, 84);
    } else if (e.kind == KkUniverse) {
      UniverseState s; int r = -1; s.limits = uniSeatLimits; s.patch = uniDraw(r, e.seed, s.limits); s.fade = .02f; q->universe = std::make_unique<UniverseAudio>(); q->universe->setHosted(true); q->universe->activate(true); q->universe->setKey(root, c->chord); q->universe->submit(s); q->universe->transport(true, .8f);
    } else {   // FIREFLIES' synth: one of its voices that need nothing after them, struck in turn so that notes ring over each other
      Rnd d{e.seed | 1u}; for (int k = 0; k < 8; ++k) d.u(); int v = 0; do v = d.below(pulseTimbres()); while (pulseTimbre(v).stages.any()); q->longest = v; const auto &t = pulseTimbre(v); q->low = std::clamp(t.low + d.below(std::max(1, t.high - t.low - 18)), 24, 90); high = std::max(t.high, q->low + 7); const PulseShape shape{v, e.seed, d.u(-.5f, .5f), d.u(-.3f, .4f), .6f}; for (int k = 0; k < 4; ++k) { q->pulse.push_back(pulseVoice(0)); q->pulse.back()->shape(shape); }
    }
    for (int n = q->low; n <= std::min(high, q->low + 26); ++n) if (in(n)) q->scale.push_back(n); if (q->scale.empty()) q->scale.push_back(q->low); c->player.push_back(std::move(q));
  }
  return c;
}

// ---- a HOLD: the sound's spectrum at a place that moves slowly or not at all, its phases thrown anew each time. Filled ahead of what is played.
struct SeancePlayer::Hold {
  std::atomic<int> state{0};   // 0 free, 1 asked for, 2 filled as it is played, 3 let go (whoever fills frees it)
  std::atomic<int64_t> made{0}, played{0}; std::vector<float> ring = std::vector<float>(size_t(HoldRing) * 2);
  std::shared_ptr<SeanceCast> cast; std::shared_ptr<const SeanceScore> of; const SeanceSound *a = nullptr; SeanceEvent e;   // set while free, by who asks
  std::vector<int16_t> copy; const int16_t *from = nullptr; int frames = 0; float make = 1; std::vector<float> sum[2]; Rnd rnd; int64_t gone = 0; float even = 0;
};
struct SeancePlayer::Work {
  virtual ~Work() = default; virtual void fill(Hold &, int ahead) = 0;
};
namespace {
template <int N, class H> void holdFill(H &h, int ahead, const attic::RealFft<N> &fft, std::vector<float> *x, std::vector<float> *X, std::vector<float> &z, std::vector<float> &mag, std::vector<float> &run) {
  constexpr int Hop = N / 4, Bins = N / 2 + 1;
  if (h.state.load(std::memory_order_acquire) == 3) { h.cast.reset(); h.of.reset(); h.state.store(0, std::memory_order_release); return; }
  if (h.state.load(std::memory_order_acquire) == 1) {
    h.rnd.s = h.e.seed | 1u; h.gone = 0; h.even = 0; h.made.store(0); h.played.store(0); for (auto &s : h.sum) s.assign(size_t(N), 0.f); const int k = h.e.sound - SeanceHeard; h.from = nullptr; h.make = 1;
    if (k >= 0 && k < int(h.cast->player.size()) && h.cast->player[size_t(k)]->written.load() > 2 * Sr) { const auto &p = *h.cast->player[size_t(k)]; const int64_t w = p.written.load(); const int n = int(std::min<int64_t>(w, SeanceHeardFrames - Sr / 2)); h.copy.resize(size_t(n) * 2); for (int i = 0; i < n; ++i) for (int c = 0; c < 2; ++c) h.copy[size_t(i * 2 + c)] = p.heard[size_t((w - n + i) % SeanceHeardFrames) * 2 + size_t(c)].load(std::memory_order_relaxed); h.from = h.copy.data(); h.frames = n; }
    else { const auto &s = *h.a; h.from = s.pcm.data(); h.frames = s.frames; h.make = .1f / s.loud; }
    h.state.store(2, std::memory_order_release);
  }
  if (h.state.load(std::memory_order_acquire) != 2) return; const float *w = bell();
  while (h.made.load(std::memory_order_relaxed) - h.played.load(std::memory_order_acquire) < ahead) {
    const float t = std::min(1.f, float(double(h.gone) / (double(h.e.seconds) * Sr))); const double at = double(h.e.start + (h.e.end - h.e.start) * t) * h.frames, from = std::clamp(at, 0., std::max(0., double(h.frames) - N * double(h.e.rate)));
    for (int c = 0; c < 2; ++c) { for (int i = 0; i < N; ++i) { const double q = from + i * double(h.e.rate); const int j = int(q); float v = 0; if (j + 1 < h.frames) { const float a = h.from[size_t(j) * 2 + size_t(c)], b = h.from[size_t(j + 1) * 2 + size_t(c)]; v = a + (b - a) * float(q - j); } x[c][size_t(i)] = v * (h.make / 32768.f) * w[size_t(int64_t(i) * 1024 / N)]; } fft.forward(x[c].data(), X[c].data(), z.data()); }
    if (h.e.tones > 0 || h.e.breath > 0) {   // a bin well above those around it is a tone; what is left is breath
      double before = 0, after = 0; run[0] = 0; for (int k = 0; k < Bins; ++k) { const size_t j = size_t(k) * 2; const float m = X[0][j] * X[0][j] + X[0][j + 1] * X[0][j + 1] + X[1][j] * X[1][j] + X[1][j + 1] * X[1][j + 1]; mag[size_t(k)] = m; before += m; run[size_t(k) + 1] = run[size_t(k)] + std::sqrt(m); }
      for (int k = 0; k < Bins; ++k) { const int a = std::max(0, k - 40), b = std::min(Bins, k + 41); const float mean = (run[size_t(b)] - run[size_t(a)]) / float(b - a), r = std::sqrt(mag[size_t(k)]) / (mean + 1e-9f), tone = std::clamp((r - 1.6f) * 1.2f, 0.f, 1.f), g = h.e.tones > 0 ? 1 - h.e.tones * (1 - tone) : 1 - h.e.breath * tone; for (int c = 0; c < 2; ++c) { X[c][size_t(k) * 2] *= g; X[c][size_t(k) * 2 + 1] *= g; } after += double(mag[size_t(k)]) * g * g; }
      const float up = float(std::min(5., std::sqrt(before / std::max(1e-12, after)))); for (int c = 0; c < 2; ++c) for (float &v : X[c]) v *= up;
    }
    {   // as loud where the sound has nearly died away as where it is full: a HOLD carries what is on it
      double p = 0; for (const auto *s : {&X[0], &X[1]}) for (float v : *s) p += double(v) * v; const float rms = float(std::sqrt(p / N * 2 / N / .375 / 2)), want = std::clamp(.1f / std::max(1e-5f, rms), .3f, 12.f); h.even = h.even <= 0 ? want : h.even + (want - h.even) * .35f; for (auto *s : {&X[0], &X[1]}) for (float &v : *s) v *= h.even;
    }
    for (int k = 1; k + 1 < Bins; ++k) { const int a = int(h.rnd.u() * 1024), b = (a + 256) & 1023; const float s = 1 - 2 * w[a], q = 1 - 2 * w[b]; for (int c = 0; c < 2; ++c) { float *p = X[c].data() + k * 2; const float re = p[0], im = p[1]; p[0] = re * s - im * q; p[1] = re * q + im * s; } }   // (the same turn in both ears: each sound stays where it was)
    for (int c = 0; c < 2; ++c) { X[c][0] = X[c][1] = X[c][size_t(Bins - 1) * 2] = X[c][size_t(Bins - 1) * 2 + 1] = 0; fft.inverse(X[c].data(), x[c].data(), z.data()); auto &s = h.sum[c]; for (int i = 0; i < N; ++i) s[size_t(i)] += x[c][size_t(i)] * w[size_t(int64_t(i) * 1024 / N)] * 1.15f; }
    const int64_t to = h.made.load(std::memory_order_relaxed); for (int i = 0; i < Hop; ++i) for (int c = 0; c < 2; ++c) h.ring[size_t((to + i) & (HoldRing - 1)) * 2 + size_t(c)] = h.sum[c][size_t(i)];
    for (auto &s : h.sum) { std::copy(s.begin() + Hop, s.end(), s.begin()); std::fill(s.end() - Hop, s.end(), 0.f); } h.gone += Hop; h.made.store(to + Hop, std::memory_order_release);
  }
}
}
struct SeanceVoiceGrain { double at = 0, step = 1; int n = 0, len = 0; float l = 0, r = 0; };
// An effect: one voice's, while it sounds and a while longer
struct SeancePlayer::Effect {
  static constexpr int Line = 1 << 18; bool busy = false; int kind = SxNone; PulseChain chain; std::vector<float> line = std::vector<float>(size_t(Line) * 2); int at = 0, tap[4]{}; int64_t used = 0; float amp[4]{}, side[4]{}, low[4][2]{}; double turn = 0, step = 0; float p[2][8][2]{}, q[2][8][2]{}, late[2]{}, mix = .5f; Rnd dice; int left = 0, len = 0, from = 0; float gate = 1, want = 1;   // left: of a hole or what is between two (TEAR), of a slice (MIRROR)
  int begin(const SeanceEvent &e, float hz) {   // returns the frames it goes on for after its sound
    kind = e.fx; Rnd d{(e.seed * 2246822519u) | 1u}; for (int k = 0; k < 6; ++k) d.u(); const float m = e.much; mix = 1; PulseStages s; at = 0; used = 0;
    if (kind == SxComb) { s.filter = d.u() < .6f ? PfCombPlus : PfCombMinus; s.cutoff = d.u(.45f, .9f); s.reso = .45f + .4f * m; s.sweep = d.u() < .5f ? 0.f : .25f; }
    if (kind == SxFold) { s.drive = PdFold; s.amount = .15f + .55f * m; } if (kind == SxValve) { s.drive = PdValve; s.amount = .3f + .5f * m; } if (kind == SxCrush) { s.bits = .35f + .35f * m; s.rate = d.u(.05f, .3f) * (.5f + m); }
    if (s.any()) { chain.quiet(); chain.set(s, .9f); chain.strike(0, hz, .002f, .5f); return kind == SxComb ? Sr : Sr / 8; }
    if (kind == SxShift) { turn = 0; step = double(d.u(45, 60 + 240 * m)) * (d.u() < .5f ? -1 : 1) / Sr; std::memset(p, 0, sizeof p); std::memset(q, 0, sizeof q); late[0] = late[1] = 0; mix = .4f + .4f * m; return Sr / 20; }
    dice.s = (e.seed * 3266489917u) | 1u; left = len = 0; gate = want = 1;
    if (kind == SxRing) { turn = 0; step = double(std::clamp(hz * d.u(1.3f, 5 + 14 * m), 40.f, 5000.f)) / Sr; mix = .4f + .5f * m; return Sr / 100; }
    if (kind == SxTear) { mix = m; return Sr / 100; }
    if (kind == SxMirror) { mix = .5f + .4f * m; return Sr; }
    float t = d.u(.16f, .42f); for (int k = 0; k < 4; ++k) { tap[k] = int(std::min(t, 5.2f) * Sr); amp[k] = (.3f + .4f * m) * std::pow(.66f, float(k)); side[k] = d.u(-.9f, .9f); low[k][0] = low[k][1] = 0; t += t * d.u(.35f, 1.15f); } return tap[3] + Sr / 4;   // (each farther from the last than that one was, and none by the same share: nothing one could count)
  }
  // two chains of allpasses, a quarter of a turn apart (Olli Niemitalo's)
  float quarter(int c, int way, float x) { static const float a[2][4] = {{.6923878f, .9360654322959f, .9882295226860f, .9987488452737f}, {.4021921162426f, .8561710882420f, .9722909545651f, .9952884791278f}}; for (int k = 0; k < 4; ++k) { float *in = p[c][way * 4 + k], *out = q[c][way * 4 + k]; const float y = a[way][k] * a[way][k] * (x + out[1]) - in[1]; in[1] = in[0]; in[0] = x; out[1] = out[0]; out[0] = std::fabs(y) < 1e-15f ? 0 : y; x = y; } return x; }
  void run(float *x, int n, bool sounding) {   // stereo, in place
    if (kind == SxShift) { for (int i = 0; i < n; ++i) { const float co = float(std::cos(2 * M_PI * turn)), si = float(std::sin(2 * M_PI * turn)); turn += step; turn -= std::floor(turn); for (int c = 0; c < 2; ++c) { const float in = x[i * 2 + c], a = quarter(c, 0, in), b = quarter(c, 1, in), y = late[c] * co - b * si; late[c] = a; x[i * 2 + c] = in * (1 - mix) + y * mix; } } return; }
    if (kind == SxRing) { for (int i = 0; i < n; ++i) { const float by = 1 - mix + mix * 1.4142f * float(std::sin(2 * M_PI * turn)); turn += step; turn -= std::floor(turn); x[i * 2] *= by; x[i * 2 + 1] *= by; } return; }
    if (kind == SxTear) { for (int i = 0; i < n; ++i) { if (--left < 0) { want = want > .5f ? 0.f : 1.f; left = int(Sr * (want > .5f ? dice.u(.03f, .5f - .35f * mix) : dice.u(.015f, .05f + .3f * mix))); } gate += std::clamp(want - gate, -.01f, .01f); x[i * 2] *= gate; x[i * 2 + 1] *= gate; } return; }
    if (kind == SxMirror) { const float *w = bell(); for (int i = 0; i < n; ++i) {   // a slice of what has just been, backwards, over the sound; then another
        line[size_t(at) * 2] = x[i * 2]; line[size_t(at) * 2 + 1] = x[i * 2 + 1]; ++used; if (left <= 0) { const int ask = int(Sr * dice.u(.22f, .95f)); if (used > ask) { len = left = ask; from = at; } }
        x[i * 2] *= 1 - .6f * mix; x[i * 2 + 1] *= 1 - .6f * mix; if (left > 0) { const size_t j = size_t((from - (len - left) + Line) & (Line - 1)) * 2; const float g = w[size_t(int64_t(len - left) * 1024 / len)] * mix * 1.3f; x[i * 2] += line[j] * g; x[i * 2 + 1] += line[j + 1] * g; --left; } at = (at + 1) & (Line - 1); } return; }
    if (kind == SxScatter) { for (int i = 0; i < n; ++i) { line[size_t(at) * 2] = x[i * 2]; line[size_t(at) * 2 + 1] = x[i * 2 + 1]; ++used; for (int k = 0; k < 4; ++k) { if (used <= tap[k]) continue; const size_t j = size_t((at - tap[k] + Line) & (Line - 1)) * 2; const float dull = .55f / (1 + .6f * float(k)), l = side[k] < 0 ? 1.f : 1 - side[k], r = side[k] > 0 ? 1.f : 1 + side[k]; low[k][0] += dull * (line[j] - low[k][0]); low[k][1] += dull * (line[j + 1] - low[k][1]); x[i * 2] += low[k][0] * amp[k] * l; x[i * 2 + 1] += low[k][1] * amp[k] * r; } at = (at + 1) & (Line - 1); } return; }
    for (int k = 0; k + PulseBlock <= n; k += PulseBlock) { float l[PulseBlock], r[PulseBlock]; for (int i = 0; i < PulseBlock; ++i) { l[i] = x[(k + i) * 2]; r[i] = x[(k + i) * 2 + 1]; } if (!chain.run(l, r, sounding)) { std::fill(l, l + PulseBlock, 0.f); std::fill(r, r + PulseBlock, 0.f); } for (int i = 0; i < PulseBlock; ++i) { x[(k + i) * 2] = l[i]; x[(k + i) * 2 + 1] = r[i]; } }
  }
};
struct SeancePlayer::Voice {
  bool on = false; SeanceEvent e; std::shared_ptr<SeanceCast> cast; std::shared_ptr<const SeanceScore> of; const SeanceSound *a = nullptr; SeanceCast::Player *p = nullptr; Hold *hold = nullptr; double pos = 0; int64_t age = 0, n = 0; float gl = 0, gr = 0, wasL = 0, wasR = 0, meter = 0; Tone low, high; Svf fl[2], fh[2]; Rnd rnd; std::vector<SeanceVoiceGrain> grain; double due = 0;
  std::array<float, 20> y1{}, y2{}; std::array<float, 10> c1{}, c2{}, amp{}; int bodies = 0; float make = 1, power = 0; int step = 0; float gapWas = 0, gapBefore = 0; float let = 1, letBy = 0; Effect *fx = nullptr; int64_t end = 0; float shape = 0; int lane = 0;   // lane: SOUNDS, or the engine it is made of
};
namespace {
template <int N> struct Filler {
  attic::RealFft<N> fft; std::vector<float> x[2], X[2], z, mag, run; Filler() : z(size_t(N) + 2), mag(size_t(N) / 2 + 1), run(size_t(N) / 2 + 2) { fft.init(); for (auto &v : x) v.resize(size_t(N)); for (auto &v : X) v.resize(size_t(N) + 2); }
};
}
SeancePlayer::SeancePlayer(const SeanceLimits &l) : limit(l), voice(size_t(l.voices + l.light)) {
  struct Live : Work { Filler<16384> f; void fill(Hold &h, int ahead) override { holdFill<16384>(h, ahead, f.fft, f.x, f.X, f.z, f.mag, f.run); } }; struct Deep : Work { Filler<65536> f; void fill(Hold &h, int ahead) override { holdFill<65536>(h, ahead, f.fft, f.x, f.X, f.z, f.mag, f.run); } };
  bell(); for (int k = 0; k < l.holds; ++k) hold.push_back(std::make_unique<Hold>()); for (auto &v : voice) v.grain.resize(size_t(l.grains)); if (l.deep) work = std::make_unique<Deep>(); else work = std::make_unique<Live>();
  for (int k = 0; k < l.effects; ++k) effect.push_back(std::make_unique<Effect>()); room = std::make_unique<MasterReverb>(); MasterSettings m; m.extra[9] = {{42, 45, 55}}; m.reverbSpace = {{12, 100, 20, 75}}; room->configure(m);   // (about four seconds, dark: a place all of it is in)
}
SeancePlayer::~SeancePlayer() = default;
void SeancePlayer::tend() { for (auto &h : hold) if (h->state.load(std::memory_order_acquire)) work->fill(*h, limit.deep ? 1 : 49152); }
void SeancePlayer::begin(std::shared_ptr<const SeanceScore> &s) { score.swap(s); clock = 0; next = 0; for (auto &q : late) q.left = 0; }
void SeancePlayer::letGo(float seconds) { for (auto &v : voice) if (v.on) v.letBy = 1 / std::max(.01f, seconds) / Sr; }
void SeancePlayer::quiet() { for (auto &v : voice) if (v.on) { if (v.p && (v.e.voice == KvPhrase || v.e.voice == KvWorld)) { v.p->busy = false; v.p->release(); } if (v.fx) { v.fx->busy = false; v.fx = nullptr; } if (v.hold) v.hold->state.store(3, std::memory_order_release); v.on = false; v.cast.reset(); v.of.reset(); v.hold = nullptr; } for (auto &q : late) q.left = 0; room->clear(); roomPeak = 0; roomHeld.fill(0); }
int SeancePlayer::sounding(const char **say, float *meter, int space, const char **by, const char **recipe) const {
  int n = 0; for (const auto &v : voice) if (v.on && n < space && *v.e.say && v.meter > .0005f) { say[n] = v.e.say; if (by) { by[n] = v.p ? v.p->name : v.a ? v.a->engine : nullptr; recipe[n] = v.p ? v.p->recipe : v.a ? v.a->recipe : nullptr; } meter[n++] = v.meter; } return n;
}

int SeancePlayer::start(const SeanceEvent &order) {
  SeanceEvent e = order; const auto &cast = score->cast; if (!cast || cast->sound.empty()) return Refused; if (strained > .85f && !e.bed && (e.voice == KvCloud || e.voice == KvRing)) return Refused;
  const SeanceSound *mine = nullptr, *body = nullptr; const bool own = e.sound >= SeanceMadeFrom && e.sound < SeanceHeard, ownBody = e.voice == KvRing && e.other >= SeanceMadeFrom; if (e.voice != KvPhrase && e.voice != KvWorld) { if (own && !(mine = score->of(e.sound))) return NotYet; if (ownBody && !(body = score->of(e.other))) return NotYet; }
  if (!e.plain && e.sound < SeanceHeard && e.sound >= 0 && e.sound < int(cast->tune.size()) && e.voice != KvPhrase && e.voice != KvWorld) e.rate *= cast->tune[size_t(e.sound)];
  Voice *v = nullptr; const int full = limit.voices + (e.voice == KvTake && (own || e.plain) ? limit.light : 0); for (int i = 0; i < full; ++i) if (!voice[size_t(i)].on) { v = &voice[size_t(i)]; break; } const int k = e.sound - SeanceHeard; float fromL = 0, fromR = 0, fromShape = 0; bool follows = false; SeanceCast::Player *p = nullptr; Hold *h = nullptr;
  if (e.voice == KvPhrase || e.voice == KvWorld) { if (e.engine < 0 || e.engine >= int(cast->player.size())) return Refused; p = cast->player[size_t(e.engine)].get(); if ((e.voice == KvPhrase) != p->plays()) return Refused; if (p->busy) { Voice *had = nullptr; for (auto &q : voice) if (q.on && q.p == p && q.e.voice == e.voice) had = &q; if (!had || had->age < had->n - int64_t(had->e.out * Sr)) return Refused; if (had->fx) { had->fx->busy = false; had->fx = nullptr; } had->on = false; had->cast.reset(); had->of.reset(); if (!v || had < v) v = had; fromL = had->wasL; fromR = had->wasR; fromShape = had->shape; follows = true; e.in = 0; } }   // (an engine whose last gesture only rings plays the next)
  if (!v) return Refused; if (e.voice == KvHold) { for (auto &q : hold) if (q->state.load(std::memory_order_acquire) == 0) { h = q.get(); break; } if (!h) return Refused; }
  v->e = e; v->cast = cast; v->p = p; v->hold = h; v->a = mine ? mine : cast->sound[size_t(k >= 0 ? 0 : std::clamp(e.sound, 0, int(cast->sound.size()) - 1))].get(); if (mine || body) v->of = score; if (!v->a) { v->cast.reset(); v->of.reset(); return Refused; }
  v->age = 0; v->n = std::max<int64_t>(Block, int64_t(double(e.seconds) * Sr)); v->rnd.s = e.seed | 1u; v->fl[0] = v->fl[1] = v->fh[0] = v->fh[1] = {}; v->meter = 0; v->due = 0; v->let = 1; v->letBy = 0; v->power = 0; v->make = 1; for (auto &g : v->grain) g.len = 0;
  const float th = (std::clamp(e.pan, -1.f, 1.f) + 1) * Pi / 4, g = lin(e.gain); v->gl = std::cos(th) * 1.4142f * g; v->gr = std::sin(th) * 1.4142f * g; v->wasL = follows ? fromL : v->gl; v->wasR = follows ? fromR : v->gr;
  if (e.voice == KvTake) { const double first = double(e.start) * v->a->frames; v->pos = e.back ? std::min(double(v->a->frames - 2), first + double(v->n) * e.rate) : first; v->make = v->a->make(); const double have = (e.back ? v->pos : v->a->frames - first) / double(e.rate); v->n = std::max<int64_t>(Block, std::min(v->n, int64_t(have))); }
  if ((e.voice == KvCloud || e.voice == KvRing) && k >= 0 && k < int(cast->player.size()) && cast->player[size_t(k)]->written.load(std::memory_order_relaxed) > 2 * Sr) v->p = cast->player[size_t(k)].get(); else if (e.voice == KvCloud || e.voice == KvRing) v->p = nullptr;
  const bool ofEngine = k >= 0 && k < int(cast->player.size()) && cast->player[size_t(k)]->written.load(std::memory_order_relaxed) > 2 * Sr; v->lane = p ? 1 + e.engine : ofEngine ? 1 + k : 0; if (!v->lane) if (const int first = 1 + int(cast->player.size()), free = SeanceLanes - first; free > 0) { const int n = int((e.seed * 2654435761u >> 16) % uint32_t(free + 1)); v->lane = n ? first + n - 1 : 0; }   // (SOUNDS has all the lanes no engine has: a sound is in one of them)
  if (e.voice == KvRing) {   // a resonator for each of the other sound's partials, ringing longer the lower it is
    const int other = std::clamp(e.other, 0, int(cast->sound.size()) - 1); const auto &b = body ? *body : *cast->sound[size_t(other)]; const float onto = body ? 1.f : cast->tune[size_t(other)]; v->bodies = std::min(10, int(b.partials.size())); if (!v->bodies) { v->cast.reset(); v->of.reset(); return Refused; } v->y1.fill(0); v->y2.fill(0);
    for (int i = 0; i < v->bodies; ++i) { const float hz = std::clamp(b.partials[size_t(i)].hz * onto, 40.f, 9000.f), ring = std::clamp(5.f * std::sqrt(200 / hz), .5f, 6.f), r = std::exp(-6.9f / (ring * Sr)); v->c1[size_t(i)] = 2 * r * std::cos(2 * Pi * hz / Sr); v->c2[size_t(i)] = r * r; v->amp[size_t(i)] = std::sqrt(b.partials[size_t(i)].level) * std::sin(2 * Pi * hz / Sr) * .08f; } v->make = .5f;
  }
  if (h) { h->e = e; h->cast = cast; h->of = v->of; h->a = v->a; h->state.store(1, std::memory_order_release); if (!limit.ahead) tend(); }
  if (p) { p->busy = true; v->step = v->rnd.below(int(p->scale.size())); v->gapWas = v->gapBefore = 0; }
  v->shape = fromShape; v->fx = nullptr; v->end = v->n; if (e.fx != SxNone && strained < .75f) for (auto &q : effect) if (!q->busy) { q->busy = true; v->fx = q.get(); float hz = 440 * std::exp2(float(cast->root + 48 - 69) / 12); if (p && !p->scale.empty()) hz = 440 * std::exp2(float(p->scale[0] - 69) / 12); v->end = v->n + q->begin(e, hz); break; }
  v->on = true; return Started;
}
void SeancePlayer::block(float (*part)[128], float *away, float *sent, int n) {
  static_assert(Block * 2 == 128, "a lane's block");
  float x[Block * 2], raw[Block * 2]; const float *w = bell();
  for (auto &v : voice) {
    if (!v.on) continue; const auto &e = v.e; std::fill(x, x + n * 2, 0.f); bool wait = false;
    auto grains = [&](float many) {   // new ones due, then all of them
      const float gap = Sr / std::max(.2f, many * (strained > .7f ? .5f : 1.f)); v.due -= n; const float along = float(double(v.age) / double(v.n)), place = e.start + (e.end - e.start) * along;
      for (int guard = 0; v.due <= 0 && guard < 4; ++guard) { v.due += double(gap * v.rnd.u(.4f, 1.6f)); for (auto &g : v.grain) if (!g.len) { g.len = std::max(64, int(e.grain * v.rnd.u(.7f, 1.3f) * Sr)); g.n = 0; g.step = e.rate; const float pan = (v.rnd.u(-.8f, .8f) + 1) * Pi / 4; g.l = std::cos(pan) * 1.4142f; g.r = std::sin(pan) * 1.4142f; const float to = std::clamp(place + v.rnd.u(-.06f, .06f), 0.f, 1.f);
        if (v.p) { const int64_t have = std::min<int64_t>(v.p->written.load(std::memory_order_relaxed), SeanceHeardFrames - 2 * Sr); g.at = double(v.p->written.load(std::memory_order_relaxed) - have) + double(to) * double(std::max<int64_t>(0, have - g.len - Sr / 2)); } else g.at = double(to) * std::max(0., double(v.a->frames) - g.len * double(g.step) - 2); break; } }
      const float over = std::max(1.f, many * e.grain), gain = 1.5f / std::sqrt(over) * (v.p ? 1.f : v.a->make());
      for (auto &g : v.grain) if (g.len) { const int to = std::min(n, g.len - g.n); for (int i = 0; i < to; ++i) { float l, r; if (v.p) heardAt(*v.p, g.at, l, r); else frameAt(*v.a, g.at, l, r); const float s = w[size_t(int64_t(g.n + i) * 1024 / g.len)] * gain; x[i * 2] += l * s * g.l; x[i * 2 + 1] += r * s * g.r; g.at += g.step; } g.n += to; if (g.n >= g.len) g.len = 0; }
    };
    auto levelled = [&](float &make, float &power, bool keep) {   // brought to the recordings' level, slowly; what it played is kept
      float s = 0; for (int i = 0; i < n * 2; ++i) { if (!std::isfinite(x[i])) x[i] = 0; s += x[i] * x[i]; } s /= float(n * 2); if (s > 1e-9f) power += (s - power) * (power == 0 ? 1.f : s > power ? .01f : .0015f); const float want = power > 1e-9f ? std::clamp(.1f / std::sqrt(power), .05f, 10.f) : make, by = 1 + .5f * float(n) / Sr * 2; float most = 1e-9f; for (int i = 0; i < n * 2; ++i) most = std::max(most, std::fabs(x[i])); const float top = .7f / most, was = std::min(make, top); make = std::min(top, std::clamp(want, make / (by * by), make * by));   // (a note struck out of near silence is not raised past its share)
      for (int i = 0; i < n; ++i) { const float g = was + (make - was) * float(i) / float(n); x[i * 2] *= g; x[i * 2 + 1] *= g; }
      if (keep) { const int64_t at = v.p->written.load(std::memory_order_relaxed); for (int i = 0; i < n; ++i) for (int c = 0; c < 2; ++c) v.p->heard[size_t((at + i) % SeanceHeardFrames) * 2 + size_t(c)].store(int16_t(std::clamp(x[i * 2 + c], -1.f, 1.f) * 32767), std::memory_order_relaxed); v.p->written.store(at + n, std::memory_order_release); }
    };
    if (v.age < v.n) switch (e.voice) {
      case KvTake: for (int i = 0; i < n; ++i) { float l, r; frameAt(*v.a, v.pos, l, r); x[i * 2] = l * v.make; x[i * 2 + 1] = r * v.make; v.pos += e.back ? -double(e.rate) : double(e.rate); } break;
      case KvCloud: grains(e.many); break;
      case KvRing: grains(e.many); for (int c = 0; c < 2; ++c) { for (int i = 0; i < n; ++i) raw[i] = x[i * 2 + c]; float y[Block]{}; for (int b = 0; b < v.bodies; ++b) { const size_t q = size_t(b * 2 + c); float a = v.y1[q], z = v.y2[q]; const float c1 = v.c1[size_t(b)], c2 = v.c2[size_t(b)], g = v.amp[size_t(b)] * (b % 2 == c ? 1.f : .6f); for (int i = 0; i < n; ++i) { const float t = raw[i] * g + c1 * a - c2 * z; z = a; a = t; y[i] += t; } v.y1[q] = std::fabs(a) < 1e-15f ? 0 : a; v.y2[q] = std::fabs(z) < 1e-15f ? 0 : z; } for (int i = 0; i < n; ++i) x[i * 2 + c] = y[i]; } levelled(v.make, v.power, false); break;
      case KvHold: { auto &h = *v.hold; if (!limit.ahead) work->fill(h, Block); const int64_t at = h.played.load(std::memory_order_relaxed); if (h.state.load(std::memory_order_acquire) != 2 || h.made.load(std::memory_order_acquire) - at < n) { wait = true; break; } for (int i = 0; i < n * 2; ++i) x[i] = h.ring[size_t((at + i / 2) & (HoldRing - 1)) * 2 + size_t(i & 1)]; h.played.store(at + n, std::memory_order_release); break; }
      case KvPhrase: {   // a gesture on the piece's chord: its notes wander, and lie apart as they fall; thicker towards its end, thinner, or thrown
        auto &p = *v.p; const int64_t until = v.n - int64_t(e.out * Sr); v.due -= n; for (int guard = 0; guard < 4 && v.due <= 0 && v.age < until; ++guard) {
          const float along = float(double(v.age) / double(std::max<int64_t>(1, until))), rate = std::max(.2f, e.many * (e.shape == ShGather ? .4f + 2 * along * along : e.shape == ShDisperse ? .3f + 2.2f * (1 - along) * (1 - along) : 1.f)); float gap = std::clamp(-std::log(1 - v.rnd.u() * .98f) / rate, .13f, 4.f); for (int k = 0; k < 4; ++k) { auto same = [&](float o) { return o > 0 && std::fabs(gap / o - 1) < .15f; }; if (!same(v.gapWas) && !same(v.gapBefore)) break; gap *= v.rnd.u(1.2f, 1.7f); } v.gapBefore = v.gapWas; v.gapWas = gap; v.due += double(gap) * Sr;
          const int many = int(p.scale.size()); if (many > 1) { int by = v.rnd.u() < .2f ? 3 + v.rnd.below(3) : 1 + v.rnd.below(2); if (v.rnd.u() < .5f) by = -by; if (v.step + by < 0 || v.step + by >= many) by = -by; v.step = std::clamp(v.step + by, 0, many - 1); }
          const int len = int(std::clamp(gap * v.rnd.u(.8f, 2.4f), .15f, 5.f) * Sr), vel = int(v.rnd.u(54, 100)) + (e.shape == ShGather ? int(12 * along) : 0); p.note(len, p.scale[size_t(v.step)], vel); if (v.rnd.u() < .15f && v.step + 2 < many) p.note(len, p.scale[size_t(v.step + 2)], vel - 16); }
        if (v.age < until && v.age + n >= until) p.release(); p.sound(x, n); levelled(p.make, p.power, true); break; }
      case KvWorld: v.p->sound(x, n); levelled(v.p->make, v.p->power, true); break;
    }
    if (wait) continue;   // (a HOLD not yet filled begins a moment later)
    const float t0 = float(v.age) / Sr, left = std::max(0.f, float(v.n - v.age - n) / Sr); if (v.letBy > 0) v.let = std::max(0.f, v.let - v.letBy * float(n));
    float g = 1; if (e.in > 0) { const float q = std::min(1.f, (t0 + float(n) / Sr) / e.in); g *= e.curve == 1 ? q * q * (3 - 2 * q) : std::pow(q, e.curve); } if (e.out > 0) { const float q = std::clamp(left / e.out, 0.f, 1.f); g *= q * q * (3 - 2 * q); }
    const float along = std::min(1.f, float(double(v.age) / double(v.n))), hz = e.dark == e.light ? e.dark : e.dark * std::pow(e.light / e.dark, along); const bool dim = hz < 16500, thin = e.thin > 21;
    if (dim) { v.low.set(hz); for (int c = 0; c < 2; ++c) for (int i = 0; i < n; ++i) x[i * 2 + c] = v.low.low(v.fl[c], x[i * 2 + c]); } if (thin) { v.high.set(e.thin); for (int c = 0; c < 2; ++c) for (int i = 0; i < n; ++i) x[i * 2 + c] = v.high.high(v.fh[c], x[i * 2 + c]); }
    if (e.bed && v.age < v.n) levelled(v.make, v.power, false);   // (after its filter: a dark bed carries as much as a bright one)
    // its own rise and fall, then its effect (which goes on after it), then its place
    for (int i = 0; i < n; ++i) { const float q = v.shape + (g - v.shape) * float(i + 1) / float(n); x[i * 2] *= q; x[i * 2 + 1] *= q; } v.shape = g; if (v.fx) v.fx->run(x, n, v.age < v.n);
    const float let = v.let * v.let, tl = v.gl * let, tr = v.gr * let, far_ = std::clamp(e.room, 0.f, 1.f), dry = 1 - .35f * far_; float *const out = part[v.lane]; float pk = 0; for (int i = 0; i < n; ++i) { const float f = float(i + 1) / float(n), l = x[i * 2] * (v.wasL + (tl - v.wasL) * f), r = x[i * 2 + 1] * (v.wasR + (tr - v.wasR) * f); if (std::isfinite(l) && std::isfinite(r)) { out[i * 2] += l * dry; out[i * 2 + 1] += r * dry; away[i * 2] += l * far_; away[i * 2 + 1] += r * far_; sent[v.lane] += (std::fabs(l) + std::fabs(r)) * far_; pk = std::max({pk, std::fabs(l), std::fabs(r)}); } } v.wasL = tl; v.wasR = tr; v.meter = std::max(pk, v.meter * .97f);
    v.age += n; if (v.age >= v.end || v.let <= 0) { if (v.p && (e.voice == KvPhrase || e.voice == KvWorld)) { v.p->busy = false; v.p->release(); } if (v.fx) { v.fx->busy = false; v.fx = nullptr; } if (v.hold) { v.hold->state.store(3, std::memory_order_release); if (!limit.ahead) work->fill(*v.hold, 0); v.hold = nullptr; } v.on = false; v.cast.reset(); v.of.reset(); }
  }
}
bool SeancePlayer::render(float *o, int frames, bool running, float *const *lanes, float *sends) {
  std::fill(o, o + frames * 2, 0.f);
  for (int at = 0; at < frames; at += Block) { const int n = std::min(Block, frames - at); if (running && score) { const double now = double(clock + n) / Sr; for (auto &q : late) if (q.left > 0) { const int s = start(q.e); if (s != NotYet) { q.left = 0; lost += s == Refused; } else if ((q.left -= n) <= 0) { q.left = 0; ++lost; } }
      while (next < score->events.size() && score->events[next].at < now) { const auto &e = score->events[next++]; const int s = start(e); if (s == Started) continue; Late *free = nullptr; if (s == NotYet) for (auto &q : late) if (q.left <= 0) { free = &q; break; } if (free) { free->e = e; free->left = int(std::min(8.f, std::max(1.f, e.seconds)) * Sr); } else ++lost; } clock += n; }
    float away[Block * 2]{}, part[SeanceLanes][Block * 2]{}, sent[SeanceLanes]{}; block(part, away, sent, n); for (int k = 0; k < SeanceLanes; ++k) { for (int i = 0; i < n * 2; ++i) o[at * 2 + i] += part[k][i]; if (lanes) std::copy(part[k], part[k] + n * 2, lanes[k] + at * 2); }
    if (sends) std::copy(away, away + n * 2, sends + at * 2);
    static const float keep = std::exp(-float(Block) / (4.f * Sr)); float all = 0; for (int k = 0; k < SeanceLanes; ++k) all += roomHeld[size_t(k)] = std::max(sent[k], roomHeld[size_t(k)] * keep); const auto was = roomShare; if (all > 1e-12f) for (int k = 0; k < SeanceLanes; ++k) roomShare[size_t(k)] = roomHeld[size_t(k)] / all;
    float in = 0; for (int i = 0; i < n * 2; ++i) in = std::max(in, std::fabs(away[i])); if (roomWant <= 0 && roomNow <= 0) continue; if (in > 1e-5f) roomPeak = 1; if (roomPeak < 1e-5f) continue; float pk = 0;   // (nothing in it and nothing left of it: it rests)
    for (int i = 0; i < n; ++i) { roomNow += std::clamp(roomWant - roomNow, -1.f / 8192, 1.f / 8192); float l = 0, r = 0; room->process(away[i * 2] * .7f, away[i * 2 + 1] * .7f, l, r); if (!std::isfinite(l)) l = 0; if (!std::isfinite(r)) r = 0; pk = std::max({pk, std::fabs(l), std::fabs(r)}); l *= roomNow * 1.4f; r *= roomNow * 1.4f; o[(at + i) * 2] += l; o[(at + i) * 2 + 1] += r; if (lanes) for (int k = 0; k < SeanceLanes; ++k) { const float q = was[size_t(k)] + (roomShare[size_t(k)] - was[size_t(k)]) * float(i + 1) / float(n); lanes[k][(at + i) * 2] += l * q; lanes[k][(at + i) * 2 + 1] += r * q; } } roomPeak = std::max(pk, roomPeak * .99f); }
  if (roomNow > 0 && roomPeak > 1e-4f) return true; for (const auto &v : voice) if (v.on) return true; return false;
}
} // namespace amalthea
