// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' group at work (fireflies_engine.hpp).
#include "fireflies_engine.hpp"
#include "core.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace { constexpr float BlockSeconds = PulseBlock / PulseRate; constexpr float GroupGain = .27f; }
FirefliesEngine::FirefliesEngine() { for (auto &v : voice) v = pulseVoice(0); field.reset(1); }
void FirefliesEngine::set(const FirefliesPatch &n, const FirefliesKey &k, bool c, float b) {
  moved(n); for (int i = n.bodies; i < p.bodies; ++i) voice[size_t(i)]->rest(); p = n; key = k; clock = c; bpm = b; set_ = firefliesField(p, clock, bpm);
  for (int i = 0; i < p.bodies; ++i) { const auto &o = p.body[size_t(i)]; voice[size_t(i)]->shape({o.voice, o.seed, o.tone, p.colour, p.bloom}); }
  GroupSet q; q.object = p.object; q.shape = p.shape; q.memory = p.memory; q.share = p.share; q.third = p.third; q.air = p.air; q.colour = p.colour; q.open = p.open; q.mask = key.mask; q.root = key.root; for (int i = 0; i < FirefliesMost; ++i) { const auto &o = p.body[size_t(i)]; q.body[size_t(i)] = {o.voice, o.seed, o.tone, o.length}; } group.set(q);
}
void FirefliesEngine::moved(const FirefliesPatch &n) {
  if (std::abs(n.bodies - p.bodies) != 1) return; const auto &few = n.bodies < p.bodies ? n : p, &many = n.bodies < p.bodies ? p : n; const int last = few.bodies; auto same = [](const PulseBody &a, const PulseBody &b) { return a.seed == b.seed && a.voice == b.voice && a.note == b.note; };
  int at = 0; while (at < last && same(few.body[size_t(at)], many.body[size_t(at)])) ++at; if (at == last) return; for (int k = at; k < last; ++k) if (!same(few.body[size_t(k)], many.body[size_t(k + 1)])) return;
  const int from = &few == &n ? at : last, to = &few == &n ? last : at; field.move(from, to); group.move(from, to); pulseMoved(voice, from, to); pulseMoved(training, from, to); pulseMoved(together, from, to); pulseMoved(gl, from, to); pulseMoved(gr, from, to); pulseMoved(meter, from, to); pulseMoved(flash, from, to); pulseMoved(hits, from, to);
}
void FirefliesEngine::start() { running = true; beat = 0; rounds = 0; chord = 0; sinceRound = 9; together.fill(false); field.reset(p.seed); if (clock && p.pull > .3f) field.align(); }
void FirefliesEngine::stop() { running = false; for (auto &v : voice) v->rest(); }
void FirefliesEngine::quiet() { for (auto &v : voice) v->quiet(); group.quiet(); meter.fill(0); }
// Alone, a pulse holds to one note of the ground chord. In step, all take the group's chord, and it moves on.
int FirefliesEngine::noteOf(int b, bool with, int beside) const {
  static const int tones[FirefliesMost] = {0, 4, 2, 6, 0, 4, 8, 2}, alone[FirefliesMost] = {0, 4, 0, 1, 4, 0, 4, 2};
  const int near = p.body[size_t(b)].note + (beside ? 7 : 0);
  if (key.held) { const int pc = key.note[size_t((b + beside) % key.held)] % 12; if (b == 0) { int low = 127; for (int k = 0; k < key.held; ++k) low = std::min(low, int(key.note[size_t(k)])); return near - ((near - low) % 12 + 12) % 12 + (((near - low) % 12 + 12) % 12 > 6 ? 12 : 0); } int o = near - ((near - pc) % 12 + 12) % 12; return near - o > 6 ? o + 12 : o; }
  const auto &c = pulseChords(p.chords); const int degree = with ? c.root[chord % c.many] + tones[(b + beside) & 7] : alone[(b + beside) & 7]; return pulseNote(near, degree, key.mask, key.root);
}
bool FirefliesEngine::block(float (*l)[PulseBlock], float (*r)[PulseBlock]) {
  playedMany = 0; for (auto &f : flash) f *= .985f;
  if (running) {
    const float rate = PulseField::rateFor(set_); sinceRound += double(BlockSeconds) * rate; beat += double(BlockSeconds) * bpm / 60; PulseStrike q[24]; const double at = clock ? beat * 60 / bpm * rate : 0; const int n = field.step(set_, BlockSeconds, at, q, 24);
    for (int k = 0; k < n; ++k) {
      const auto &s = q[k]; const size_t b = s.body; const int frame = std::clamp(int(s.at * PulseBlock), 0, PulseBlock - 1); const bool top = field.phase(int(b)) < .02f;
      const float apart = std::clamp(-field.pullNow(), 0.f, 1.f), a = apart > .05f ? 0.f : s.agree; together[b] = together[b] ? a > .45f : a > .75f;
      if (together[b] && top && sinceRound > .45) { sinceRound = 0; ++rounds; chord = int(rounds / uint32_t(std::max(1, pulseChords(p.chords).rounds))); }   // (one round of the group, whoever gets there first)
      const auto &o = p.body[b]; PulseHit h; h.at = frame; const int note = noteOf(int(b), together[b], 0); h.hz = 440 * std::exp2(float(note - 69) / 12); if (together[b] && b && p.bloom > .25f && s.whole > .7f) { const int two = noteOf(int(b), true, 1); if (two != note) h.second = 440 * std::exp2(float(two - 69) / 12); }
      const auto &t = pulseTimbre(o.voice); h.open = std::clamp(p.open + (o.length - .5f) * .3f, 0.f, 1.f); if (t.attack > .05f) h.open = std::max(h.open, .5f); h.agree = std::max(a, .55f * apart); const auto ratio = pulseRatio(p.agreement, int(b)); h.strength = top || ratio.up == 1 ? 1.f : .72f; const float struck = h.strength; float first, second; groupShares(p.shape, first, second);
      if (first > 0) { h.strength *= first; voice[b]->strike(h); training[b] = true; } else if (training[b]) { training[b] = false; voice[b]->rest(); }   // (the group has taken the sound over)
      GroupStrike w; w.body = int(b); w.at = frame; w.hz = h.hz; w.second = h.second; w.strength = struck; w.bodies = p.bodies; for (int j = 0; j < FirefliesMost; ++j) w.phase[size_t(j)] = field.phase(j); w.gathered = apart > .05f ? 1.f : s.whole; w.apart = apart > .05f; group.strike(w);
      flash[b] = 1; ++hits[b]; if (playedMany < int(played.size())) played[size_t(playedMany++)] = {uint8_t(b), uint8_t(std::clamp(note, 0, 127)), std::clamp(.45f + .4f * a, 0.f, 1.f) * struck, frame};
    }
  }
  bool any = false; const float whole = GroupGain * firefliesRecipeGain(p.recipe) * std::sqrt(5.f / float(std::max(1, p.bodies))); std::array<bool, FirefliesMost> sounds; for (int b = 0; b < FirefliesMost; ++b) sounds[size_t(b)] = voice[size_t(b)]->render(l[b], r[b]); const bool ours = group.render(l, r);   // (the voices write their lanes, the group adds to them)
  for (int b = 0; b < FirefliesMost; ++b) {
    const size_t i = size_t(b); if (!sounds[i] && !ours) { meter[i] *= .97f; continue; } any = true; const auto &o = p.body[i]; const float g = o.level * o.level * 1.5625f * whole, tl = g * std::min(1.f, 1 - o.pan), tr = g * std::min(1.f, 1 + o.pan), sl = fresh ? 0 : (tl - gl[i]) / PulseBlock, sr = fresh ? 0 : (tr - gr[i]) / PulseBlock; if (fresh) { gl[i] = tl; gr[i] = tr; } float pk = 0;
    for (int k = 0; k < PulseBlock; ++k) { gl[i] += sl; gr[i] += sr; l[b][k] *= gl[i]; r[b][k] *= gr[i]; pk = std::max(pk, std::max(std::fabs(l[b][k]), std::fabs(r[b][k]))); } meter[i] = std::max(pk, meter[i] * .985f);
  }
  fresh = false; return any;
}
void FirefliesEngine::view(FirefliesState::View &v) const {
  for (int b = 0; b < FirefliesMost; ++b) { const size_t i = size_t(b); v.phase[i] = field.phase(b); v.agree[i] = field.agree(b); v.flash[i] = flash[i]; v.meter[i] = meter[i]; v.rate[i] = running ? field.rateOf(b) : 0; v.hits[i] = hits[i]; } v.whole = field.whole(); v.pull = running ? field.pullNow() : p.pull; v.holds = field.holds(); const auto &q = group.seen(); v.petal = q.petal; v.from = q.from; v.took = q.took; v.air = q.air; v.thirds = q.thirds; v.thirdA = q.thirdA; v.thirdB = q.thirdB; ++v.serial;
}
int FirefliesEngine::struck(FirefliesPlayed *o, int room) { const int n = std::min(room, playedMany); std::copy(played.begin(), played.begin() + n, o); return n; }

float firefliesOut(float x) { const float a = std::fabs(x); if (a <= .5f) return x; const float y = .5f + .42f * std::tanh((a - .5f) / .42f); return x < 0 ? -y : y; }
FirefliesHeard firefliesRenderOffline(FirefliesPatch p, double seconds, std::vector<float> *st, int root, int scale, bool clock, float bpm, double stopAt, void (*turn)(FirefliesPatch &, double)) {
  auto e = std::make_unique<FirefliesEngine>(); FirefliesKey k; k.mask = scaleMask(scale); k.root = root; e->set(p, k, clock, bpm); e->start(); FirefliesHeard o; static thread_local float l[FirefliesMost][PulseBlock], r[FirefliesMost][PulseBlock]; const int blocks = int(seconds / BlockSeconds); double sum = 0, di = 0; float was = 0; std::vector<double> part; double in = 0; int inMany = 0, played = 0; long together = 0, apart = 0; FirefliesPlayed q[24];
#if defined(__aarch64__)
  uint64_t fp; asm volatile("mrs %0, fpcr" : "=r"(fp)); asm volatile("msr fpcr, %0" ::"r"(fp | uint64_t(1) << 24));
#endif
  const auto t0 = std::chrono::steady_clock::now();
  for (int b = 0; b < blocks; ++b) {
    const double at = b * double(BlockSeconds); if (turn) { turn(p, at); e->set(p, k, clock, bpm); } if (stopAt >= 0 && at >= stopAt && e->running) e->stop(); const bool any = e->block(l, r); played += e->struck(q, 24); o.sines = std::max(o.sines, e->instrument().sines());
    { FirefliesState::View v; e->view(v); float a = 0; for (int i = 0; i < p.bodies; ++i) a += v.agree[size_t(i)]; a /= float(p.bodies); together += a > .8f; apart += a < .45f; }
    for (int i = 0; i < PulseBlock; ++i) { float x = 0, y = 0; if (any) for (int c = 0; c < FirefliesMost; ++c) { x += l[c][i]; y += r[c][i]; } if (!std::isfinite(x) || !std::isfinite(y)) { o.bad = true; x = y = 0; } x = firefliesOut(x); y = firefliesOut(y); if (st) { st->push_back(x); st->push_back(y); } const float m = (x + y) / 2; o.peak = std::max(o.peak, std::max(std::fabs(x), std::fabs(y))); sum += double(m) * m; di += double(m - was) * (m - was); was = m; in += double(m) * m; if (++inMany == 44100) { part.push_back(std::sqrt(in / 44100)); in = 0; inMany = 0; } }
  }
  o.starved = e->instrument().starved(); o.cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / seconds;
#if defined(__aarch64__)
  asm volatile("msr fpcr, %0" ::"r"(fp));
#endif
  o.rms = float(std::sqrt(sum / std::max(1., double(blocks) * PulseBlock))); o.bright = float(std::sqrt(di / std::max(1e-12, sum))); if (!part.empty()) o.quietest = float(*std::min_element(part.begin(), part.end())); o.together = float(together) / float(std::max(1, blocks)); o.apart = float(apart) / float(std::max(1, blocks)); o.strikes = float(played / seconds); return o;
}
} // namespace amalthea
