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
  moved(n); for (int i = n.bodies; i < p.bodies; ++i) voice[size_t(i)]->rest(); if (pace < 0 || !running || c || clock || n.seed != p.seed || n.recipe != p.recipe) pace = n.speed; if (n.seed != p.seed || n.recipe != p.recipe) pastMany = 0; p = n; key = k; clock = c; bpm = b; paced();
  for (int i = 0; i < p.bodies; ++i) { const auto &o = p.body[size_t(i)]; voice[size_t(i)]->shape({o.voice, o.seed, o.tone, p.colour, p.bloom}); chain[size_t(i)].set(o.stages, pulseTimbreMake(o.voice)); }
  GroupSet q; q.object = p.object; q.shape = p.shape; q.memory = p.memory; q.share = p.share; q.third = p.third; q.air = p.air; q.colour = p.colour; q.open = p.open; q.mask = key.mask; q.root = key.root; for (int i = 0; i < FirefliesMost; ++i) { const auto &o = p.body[size_t(i)]; q.body[size_t(i)] = {o.voice, o.seed, o.tone, o.length}; } group.set(q);
}
void FirefliesEngine::paced() { auto q = p; q.speed = pace; set_ = firefliesField(q, clock, bpm); }
void FirefliesEngine::moved(const FirefliesPatch &n) {
  if (std::abs(n.bodies - p.bodies) != 1) return; const auto &few = n.bodies < p.bodies ? n : p, &many = n.bodies < p.bodies ? p : n; const int last = few.bodies; auto same = [](const PulseBody &a, const PulseBody &b) { return a.seed == b.seed && a.voice == b.voice && a.note == b.note; };
  int at = 0; while (at < last && same(few.body[size_t(at)], many.body[size_t(at)])) ++at; if (at == last) return; for (int k = at; k < last; ++k) if (!same(few.body[size_t(k)], many.body[size_t(k + 1)])) return;
  const int from = &few == &n ? at : last, to = &few == &n ? last : at; field.move(from, to); pastMany = 0; group.move(from, to); pulseMoved(voice, from, to); pulseMoved(chain, from, to); pulseMoved(training, from, to); pulseMoved(together, from, to); pulseMoved(age, from, to); pulseMoved(place, from, to); pulseMoved(gl, from, to); pulseMoved(gr, from, to); pulseMoved(meter, from, to); pulseMoved(flash, from, to); pulseMoved(hits, from, to);
}
void FirefliesEngine::start() { running = true; beat = 0; rounds = 0; chord = 0; sinceRound = 9; together.fill(false); gone = 0; pastMany = 0; loopAt = 0; habit.clear(); age.fill(0); place.fill(0); dice = p.seed | 1; if (loop.id) seek(); field.reset(p.seed); if (clock && p.pull > .3f) field.align(); }
void FirefliesEngine::stop() { running = false; for (auto &v : voice) v->rest(); }
void FirefliesEngine::quiet() { for (auto &v : voice) v->quiet(); for (auto &c : chain) c.quiet(); group.quiet(); meter.fill(0); }
// Alone, a pulse holds to one note of the ground chord. In step, all take the group's chord, and it moves on.
int FirefliesEngine::noteOf(int b, bool with, int beside, int up, int tone) const {
  static const int tones[FirefliesMost] = {0, 4, 2, 6, 0, 4, 8, 2}, alone[FirefliesMost] = {0, 4, 0, 1, 4, 0, 4, 2};
  const int near = p.body[size_t(b)].note + (beside ? 7 : 0);
  if (key.held) { const int pc = key.note[size_t((b + beside) % key.held)] % 12; if (b == 0) { int low = 127; for (int k = 0; k < key.held; ++k) low = std::min(low, int(key.note[size_t(k)])); return near - ((near - low) % 12 + 12) % 12 + (((near - low) % 12 + 12) % 12 > 6 ? 12 : 0); } int o = near - ((near - pc) % 12 + 12) % 12; return near - o > 6 ? o + 12 : o; }
  if (tone >= 0) return pulseNote(near, tone + (beside ? 4 : 0), key.mask, key.root);
  const auto &c = pulseChords(p.chords); if (p.body[size_t(b)].own) return pulseStep(p.body[size_t(b)].note, c.root[chord % c.many] + 2 * up + (beside ? 4 : 0), key.mask, key.root);   // (its own note, carried along where the chords move)
  const int degree = with ? c.root[chord % c.many] + tones[(b + beside) & 7] : alone[(b + beside) & 7]; return pulseNote(near + (up * 7) / 2, degree + 2 * up, key.mask, key.root);
}
// What a strike plays: its place in its motif, or what the group usually plays after the note before. The lowest of a group
// larger than two keeps to its note: the ground the others move over. How hard: smooth noise, each its own.
void FirefliesEngine::think(PulseEvent &v) {
  const size_t b = v.body; if (p.swell > 0) v.struck *= 1 - .65f * p.swell * (.5f + .5f * swell(p.seed + uint32_t(b) * 0x9e37u, v.at / 5)); if (b == 0 && p.bodies > 2) return;
  if (p.growth) {
    if (growing != p.growth) { growing = p.growth; for (int k = 0; k < GrowthAges; ++k) motif[size_t(k)] = growthLine(p.growth, k); age.fill(0); place.fill(0); }
    const auto &m = motif[age[b]]; const auto &s = m.step[size_t(place[b] % m.many)]; v.up = s.up; if (s.soft) v.struck *= .62f;
    if (++place[b] >= m.many) { place[b] = 0; age[b] = uint8_t(age[b] + 1 < GrowthAges ? age[b] + 1 : 1); }   // (played through: it has grown; grown up, it starts again)
  }
  if (p.habit > 0) { dice = habitStir(dice + 0x9e3779b9u); if (float(dice >> 8) / 16777216.f < .6f * p.habit) { dice = habitStir(dice + 1); v.tone = int8_t(habit.next(float(dice >> 8) / 16777216.f)); } }
}
void FirefliesEngine::heard(int note) { if (key.held) return; for (int d = 0; d < 7; ++d) if ((pulseNote(note, d, key.mask, key.root) - note) % 12 == 0) { habit.learn(d); return; } }
// One strike, whether it comes now or came once before
void FirefliesEngine::sound(const PulseEvent &v, int frame, bool again) {
      const size_t b = v.body; if (int(b) >= p.bodies) return; const int now_ = chord; chord = v.chord;
      const auto &o = p.body[b]; PulseHit h; h.at = frame; const int note = noteOf(int(b), v.with, 0, v.up, v.tone); if (!again) heard(note); h.hz = 440 * std::exp2(float(note - 69) / 12); if (v.with && b && p.bloom > .25f && v.whole > .7f) { const int two = noteOf(int(b), true, 1, v.up, v.tone); if (two != note) h.second = 440 * std::exp2(float(two - 69) / 12); }
      const auto &t = pulseTimbre(o.voice); h.open = std::clamp(p.open + (o.length - .5f) * .3f, 0.f, 1.f); if (t.attack > .05f) h.open = std::max(h.open, .5f); h.agree = v.agree; h.move = again ? v.move : -1; const float struck = h.strength = v.struck; float first, second; groupShares(p.shape, first, second);
      if (first > 0) { h.strength *= first; voice[b]->strike(h); training[b] = true; } else if (training[b]) { training[b] = false; voice[b]->rest(); }   // (the group has taken the sound over)
      GroupStrike w; w.body = int(b); w.at = frame; w.hz = h.hz; w.second = h.second; w.strength = struck; w.bodies = p.bodies; for (int j = 0; j < FirefliesMost; ++j) w.phase[size_t(j)] = v.phase[size_t(j)]; w.gathered = v.apart ? 1.f : v.whole; w.apart = v.apart; group.strike(w); chain[b].strike(frame, h.hz, t.attack, h.open);
      flash[b] = 1; ++hits[b]; if (playedMany < int(played.size())) played[size_t(playedMany++)] = {uint8_t(b), uint8_t(std::clamp(note, 0, 127)), std::clamp(.45f + .4f * v.soft, 0.f, 1.f) * struck, frame}; chord = now_;
}
// ---- FREEZE
float FirefliesEngine::pulseRate() const { return loop.id ? set_.rate * loop.rate : PulseField::rateFor(set_); }
void FirefliesEngine::take() {
  PulseLoop l; if (!pulseLoopFind(past.data(), pastMany, p.bodies, clock, l)) return; l.id = pulseLoopId(); l.serial = waitSerial; l.rate = set_.rate > 0 ? PulseField::rateFor(set_) / set_.rate : 1; const double z = past[size_t(pastMany - 1)].at; loop = l; waits = false; loopAt = std::max(0., gone - z); seek();
}
void FirefliesEngine::freeze(uint32_t serial) { loop.id = 0; waits = true; waitSerial = serial; if (running) take(); }
void FirefliesEngine::freeze(const PulseLoop &l) { const bool same = loop.id && loop.length == l.length; loop = l; waits = false; if (!same) loopAt = 0; seek(); }
void FirefliesEngine::thaw() {   // the last time round is what was played
  waits = false; if (!loop.id) return; pastMany = 0; for (int k = 0; k < loop.many; ++k) { auto e = loop.event[size_t((loopNext + k) % loop.many)]; double ago = loopAt - e.at; if (ago < 0) ago += loop.length; e.at = gone - ago; past[size_t(pastMany++)] = e; }
  if (pastMany) { chord = past[size_t(pastMany - 1)].chord; rounds = uint32_t(chord * std::max(1, pulseChords(p.chords).rounds)); } sinceRound = 0; loop.id = 0;
}
void FirefliesEngine::seek() { if (loop.length <= 0 || loop.many <= 0) { loop.id = 0; return; } loopAt = std::fmod(loopAt, loop.length); loopNext = 0; while (loopNext < loop.many && loop.event[size_t(loopNext)].at < loopAt - 1e-9) ++loopNext; if (loopAt > 0 && loopNext == 0) loopNext = 1; }
void FirefliesEngine::round() {
  const double step = double(BlockSeconds) * pulseRate(), to = loopAt + step;
  for (int guard = 0; guard < 24; ++guard) {
    if (loopNext >= loop.many) { if (to < loop.length) break; loopAt -= loop.length; loopNext = 0; }
    const auto &e = loop.event[size_t(loopNext)]; const double end = loopAt + step; if (e.at >= end) break; sound(e, std::clamp(step > 0 ? int((e.at - loopAt) / step * PulseBlock) : 0, 0, PulseBlock - 1), true); ++loopNext;
  }
  loopAt += step;
  // where everybody stands: between the strike before and the one after
  const auto &a = loop.event[size_t((loopNext + loop.many - 1) % loop.many)], &b = loop.event[size_t(loopNext % loop.many)]; double from = a.at, till = b.at, at = loopAt; if (loopNext >= loop.many) till += loop.length; else if (loopNext == 0) from -= loop.length; const float t = till > from ? float(std::clamp((at - from) / (till - from), 0., 1.)) : 0;
  for (int k = 0; k < p.bodies; ++k) if (loop.mask >> k & 1) { const size_t i = size_t(k); float d = b.phase[i] - a.phase[i]; d -= std::floor(d); if (d > .9f) d -= 1; float v = a.phase[i] + d * t; v -= std::floor(v); field.place(k, std::min(v, .999999f)); }
}
bool FirefliesEngine::block(float (*l)[PulseBlock], float (*r)[PulseBlock]) {
  playedMany = 0; for (auto &f : flash) f *= .985f;
  if (running) {
    if (!clock && pace != p.speed) { pace += (p.speed - pace) * (BlockSeconds / .3f); if (std::fabs(p.speed - pace) < .002f * std::max(pace, .5f * FirefliesSlowest)) pace = p.speed; paced(); }   // (nobody speeds up or slows down at a stroke)
    const float rate = PulseField::rateFor(set_); sinceRound += double(BlockSeconds) * rate; beat += double(BlockSeconds) * bpm / 60; PulseStrike q[24]; const double at = clock ? beat * 60 / bpm * rate : 0; auto g = set_; g.still = loop.id != 0; const double loopStep = double(BlockSeconds) * rate; const int n = field.step(g, BlockSeconds, at, q, 24); if (loop.id) round();
    for (int k = 0; k < n; ++k) {
      const auto &s = q[k]; const size_t b = s.body; if (loop.id && (loop.mask >> b & 1)) continue; const int frame = std::clamp(int(s.at * PulseBlock), 0, PulseBlock - 1); const bool top = field.phase(int(b)) < .02f;
      const float apart = std::clamp(-field.pullNow(), 0.f, 1.f), a = apart > .05f ? 0.f : s.agree; together[b] = together[b] ? a > .45f : a > .75f;
      if (!loop.id && together[b] && top && sinceRound > .45) { sinceRound = 0; ++rounds; chord = int(rounds / uint32_t(std::max(1, pulseChords(p.chords).rounds))); }   // (one round of the group, whoever gets there first)
      PulseEvent v; v.at = gone + double(s.at) * loopStep; v.body = s.body; v.chord = uint8_t(chord); v.with = together[b]; v.apart = apart > .05f; v.agree = std::max(a, .55f * apart); v.soft = a; v.whole = s.whole; v.struck = top || pulseRatio(p.agreement, int(b)).up == 1 ? 1.f : .72f; v.move = int8_t(voice[b]->moves()); for (int j = 0; j < FirefliesMost; ++j) v.phase[size_t(j)] = field.phase(j); think(v);
      if (!loop.id) { if (pastMany == PulseHistory) { std::move(past.begin() + PulseHistory / 2, past.end(), past.begin()); pastMany = PulseHistory / 2; } past[size_t(pastMany++)] = v; } sound(v, frame, false); if (waits && !loop.id) take();
    }
    gone += loopStep;
  }
  bool any = false; const float whole = GroupGain * (p.hand ? 1.f : firefliesRecipeGain(p.recipe) * std::sqrt(5.f / float(std::max(4, p.bodies))))   /* (built by hand, a pulse more never turns the others down) */; std::array<bool, FirefliesMost> sounds; for (int b = 0; b < FirefliesMost; ++b) sounds[size_t(b)] = voice[size_t(b)]->render(l[b], r[b]); const bool ours = group.render(l, r);   // (the voices write their lanes, the group adds to them)
  for (int b = 0; b < FirefliesMost; ++b) {
    const size_t i = size_t(b); if (!chain[i].run(l[b], r[b], sounds[i] || ours)) { meter[i] *= .97f; continue; } any = true; const auto &o = p.body[i]; const float g = o.level * o.level * 1.5625f * whole, tl = g * std::min(1.f, 1 - o.pan), tr = g * std::min(1.f, 1 + o.pan), sl = fresh ? 0 : (tl - gl[i]) / PulseBlock, sr = fresh ? 0 : (tr - gr[i]) / PulseBlock; if (fresh) { gl[i] = tl; gr[i] = tr; } float pk = 0;
    for (int k = 0; k < PulseBlock; ++k) { gl[i] += sl; gr[i] += sr; l[b][k] *= gl[i]; r[b][k] *= gr[i]; pk = std::max(pk, std::max(std::fabs(l[b][k]), std::fabs(r[b][k]))); } meter[i] = std::max(pk, meter[i] * .985f);
  }
  fresh = false; return any;
}
void FirefliesEngine::view(FirefliesState::View &v) const {
  for (int b = 0; b < FirefliesMost; ++b) { const size_t i = size_t(b); v.phase[i] = field.phase(b); v.agree[i] = field.agree(b); v.flash[i] = flash[i]; v.meter[i] = meter[i]; v.rate[i] = running ? field.rateOf(b) : 0; v.hits[i] = hits[i]; } v.whole = field.whole(); v.pull = running ? field.pullNow() : p.pull; v.holds = field.holds(); v.frozen = frozen(); v.loopAt = loop.id && loop.length > 0 ? float(loopAt / loop.length) : 0.f; const auto &q = group.seen(); v.petal = q.petal; v.from = q.from; v.took = q.took; v.air = q.air; v.thirds = q.thirds; v.thirdA = q.thirdA; v.thirdB = q.thirdB; ++v.serial;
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
