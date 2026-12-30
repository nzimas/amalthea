// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' systems (fireflies.hpp): the recipes, what is drawn from them, and the harmony.
#include "fireflies.hpp"
#include "habits.hpp"
#include "core.hpp"
#include "fireflies_group.hpp"
#include "fireflies_sound.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
struct Rng { uint32_t s; explicit Rng(uint32_t x) : s((x ^ 0x9e3779b9u) * 2654435761u | 1u) { for (int k = 0; k < 6; ++k) next(); } uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; } float uni() { return float(next() >> 8) / 16777216.f; } int below(int n) { return n > 0 ? int(next() % uint32_t(n)) : 0; } float in(float a, float b) { return a + (b - a) * uni(); } };
struct Span { float lo, hi; float at(Rng &r) const { return r.in(lo, hi); } float mid() const { return (lo + hi) / 2; } };
enum Family : int { FaClose, FaSkins, FaCamps, FaGlass, FaMouths, FaMachines, FaSlow, FaPads, FaRings, FaDrive, FaCrush, FaFilter, FaComb, FaChorus, FaRuins, Families };
struct Recipe {
  const char *name; int family;
  const char *voices;          // from low to high; a group takes some of them, the first always
  int least, most;             // pulses
  Span speed;                  // rounds a second
  Span spread;                 // how far apart their own speeds are, in octaves (from the slowest to the quickest)
  const char *agreements;      // digits: which ones it may agree on
  const char *nets;            // digits
  Span pull, breath;           // (a pull below 0 pushes)
  const char *bars;            // digits: PulseBars
  Span open, colour, bloom;
  const char *chords;          // letters: a = 0
  const char *stands, *objects, *made;   // digits; made: shape, memory, share, third, air, each 0 none .. 4 all of it
};
const Recipe recipes[] = {
#include "fireflies_recipes.inc"
};
constexpr int Recipes = int(sizeof recipes / sizeof *recipes);
constexpr float levels[] = {
#include "fireflies_levels.inc"
};
constexpr PulseChords chordSets[PulseChordSets] = {
  {1, {0}, 8}, {2, {0, 3}, 4}, {2, {0, 5}, 4}, {2, {0, 4}, 8}, {3, {0, 3, 4}, 4}, {4, {0, 5, 3, 4}, 4}, {2, {0, 1}, 4}, {4, {0, 6, 5, 4}, 4},
  {4, {0, 2, 3, 1}, 4}, {3, {0, 2, 5}, 4}, {4, {0, 4, 5, 3}, 2}, {4, {0, 0, 3, 5}, 4}, {5, {0, 3, 6, 2, 5}, 4}, {3, {0, 1, 6}, 8}, {8, {0, 5, 1, 4, 0, 3, 6, 4}, 2}, {2, {0, 2}, 8}};
int digit(const char *s, Rng &r) { const int n = int(std::strlen(s)); return n ? s[r.below(n)] - '0' : 0; }
std::vector<int> voicesOf(const char *s, std::vector<std::string> *missing = nullptr) {
  std::vector<int> o; std::string w; for (const char *p = s;; ++p) { if (*p && *p != ' ') { w += *p; continue; } if (!w.empty()) { const int v = pulseTimbreOf(w.c_str()); if (v >= 0) o.push_back(v); else if (missing) missing->push_back(w); w.clear(); } if (!*p) break; } return o;
}
int registerOf(const PulseTimbre &t, float where, Rng &r) { const int lo = t.low, hi = t.high; return std::clamp(int(std::lround(float(lo) + float(hi - lo) * std::clamp(where + r.in(-.18f, .18f), 0.f, 1.f))), lo, hi); }
constexpr int Plain = 47;   // the voices of build 265 and before; a recipe of theirs draws no others
void dress(PulseBody &o) {   // its voice's stages, each a little its own way
  o.stages = pulseTimbre(o.voice).stages; auto &s = o.stages; if (!s.any()) return; Rng r(o.seed ^ 0x57a6e5u); auto by = [&](float &v, float much, float lo, float hi) { v = std::clamp(v + r.in(-much, much), lo, hi); };
  if (s.filter) { by(s.cutoff, .05f, .2f, 1); if (s.reso > 0) by(s.reso, .06f, .02f, .92f); if (s.filter < PfCombPlus && s.sweep != 0) by(s.sweep, .08f, -.8f, .8f); s.fall *= std::exp2(r.in(-.5f, .5f)); } if (s.drive) by(s.amount, .1f, .06f, 1); if (s.bits > 0) by(s.bits, .06f, .05f, .95f); if (s.rate > 0) by(s.rate, .06f, .05f, .95f); if (s.chorus > 0) by(s.chorus, .12f, .1f, 1); pulseStagesCheck(s);
}
void astray(FirefliesPatch &p, uint32_t seed) {   // a variation: the stages there are, elsewhere
  Rng r(seed ^ 0x3a9e11u); for (int b = 0; b < p.bodies; ++b) { auto &s = p.body[size_t(b)].stages; auto by = [&](float &v, float much, float lo, float hi) { v = std::clamp(v + r.in(-much, much), std::min(lo, v), std::max(hi, v)); }; if (s.filter) { by(s.cutoff, .1f, .25f, .95f); by(s.reso, .12f, .02f, .85f); if (s.filter < PfCombPlus && s.sweep != 0) by(s.sweep, .15f, -.7f, .7f); } if (s.drive) by(s.amount, .18f, .1f, .95f); if (s.bits > 0) by(s.bits, .1f, .08f, .9f); if (s.rate > 0) by(s.rate, .1f, .06f, .85f); if (s.chorus > 0) by(s.chorus, .2f, .15f, 1); }
}
void alive(FirefliesPatch &p, uint32_t seed) { Rng r(seed ^ 0x11fe11feu); p.growth = r.uni() < .75f ? 1 + r.below(Growths - 1) : 0; p.habit = r.uni() < .7f ? r.in(.15f, .55f) : 0; p.swell = r.in(.25f, .7f); }   // (dice of its own: what else a seed draws stays as it was)
PulseBody bodyOf(const Recipe &q, const std::vector<int> &v, int b, int n, Rng &r) {
  PulseBody o; o.voice = int16_t(b == 0 ? v[0] : v[size_t(std::min(int(v.size()) - 1, 1 + int(float(b - 1) / float(std::max(1, n - 1)) * float(v.size() - 1) + r.uni() * .8f)))]);
  if (b && r.uni() < .22f) o.voice = int16_t(v[size_t(r.below(int(v.size())))]);
  const auto &t = pulseTimbre(o.voice); o.note = int8_t(registerOf(t, b == 0 ? .35f : r.in(.2f, .9f), r)); o.seed = r.next() | 1; o.tone = r.in(-.6f, .6f); o.length = std::clamp(.5f + r.in(-.28f, .28f), 0.f, 1.f); (void)q; dress(o); return o;
}
// Their own speeds: evenly across the spread, shaken, dealt out so that neighbours differ
void speeds(FirefliesPatch &p, float spread, Rng &r) {
  const int n = p.bodies; std::array<float, FirefliesMost> at{}; for (int b = 0; b < n; ++b) at[size_t(b)] = n > 1 ? (float(b) / float(n - 1) - .5f) * spread + r.in(-.13f, .13f) * spread : 0;
  for (int b = n - 1; b > 0; --b) std::swap(at[size_t(b)], at[size_t(r.below(b + 1))]); float mean = 0; for (int b = 0; b < n; ++b) mean += at[size_t(b)]; for (int b = 0; b < n; ++b) p.body[size_t(b)].drift = at[size_t(b)] - mean / float(n);
}
int beatsFor(float speed) { int best = 0; for (int k = 0; k < PulseBeats; ++k) if (std::fabs(std::log2(100.f / 60 / pulseBeatsOf(k) / speed)) < std::fabs(std::log2(100.f / 60 / pulseBeatsOf(best) / speed))) best = k; return best; }
void rhythm(FirefliesPatch &p, const Recipe &q, Rng &r) {
  p.speed = q.speed.lo * std::pow(q.speed.hi / q.speed.lo, r.uni()); p.beats = beatsFor(p.speed); p.agreement = std::clamp(digit(q.agreements, r), 0, PulseAgreements - 1); p.net = std::clamp(digit(q.nets, r), 0, PulseNets - 1); p.stands = std::clamp(digit(q.stands, r), 1, PulseStands);
  for (int go = 0; go < 24; ++go) {   // one that meets and parts
    speeds(p, q.spread.at(r), r); p.pull = q.pull.at(r); p.breath = q.breath.at(r); p.bars = std::clamp(digit(q.bars, r), 0, PulseBarsMany - 1); if (go > 11) { p.breath = 1; p.pull = p.pull < 0 ? -.9f : .85f; p.bars = 2; } if (go > 17) { p.stands = 1; if (p.net != PnCamps) p.net = PnAll; p.agreement = std::min(p.agreement, 1); for (auto &b : p.body) b.drift *= .8f; } if (firefliesAlive(firefliesLife(p))) return; }
}
float grade(char c, Rng &r) { static const Span g[] = {{0, 0}, {.12f, .3f}, {.34f, .55f}, {.6f, .8f}, {.86f, 1}}; return g[std::clamp(c - '0', 0, 4)].at(r); }
void instrument(FirefliesPatch &p, const Recipe &q, Rng &r) { p.object = digit(q.objects, r); p.shape = grade(q.made[0], r); p.memory = std::min(.85f, grade(q.made[1], r)); p.share = grade(q.made[2], r); p.third = grade(q.made[3], r); p.air = grade(q.made[4], r); }
void mind(FirefliesPatch &p, const Recipe &q, Rng &r) { p.open = q.open.at(r); p.colour = q.colour.at(r); p.bloom = q.bloom.at(r); instrument(p, q, r); }
void apart(FirefliesPatch &p) {   // no two of them on one note
  for (int b = 1; b < p.bodies; ++b) for (int go = 0; go < 4; ++go) { bool same = false; for (int j = 0; j < b; ++j) same |= std::abs(p.body[size_t(j)].note - p.body[size_t(b)].note) < 3; if (!same) break; const auto &t = pulseTimbre(p.body[size_t(b)].voice); int n = p.body[size_t(b)].note + 5; if (n > t.high) n = t.low + (n - t.high); p.body[size_t(b)].note = int8_t(n); }
}
// By hand: any voice there is, one the group has not got yet; it keeps to a note of its own
PulseBody handBody(const FirefliesPatch &p, int b, Rng &r) {
  PulseBody o; for (int go = 0; go < 12; ++go) { o.voice = int16_t(r.below(pulseTimbres())); bool there = false; for (int j = 0; j < p.bodies; ++j) there |= j != b && p.body[size_t(j)].voice == o.voice; if (!there) break; }
  o.note = int8_t(registerOf(pulseTimbre(o.voice), r.in(.25f, .75f), r)); o.seed = r.next() | 1; o.tone = r.in(-.5f, .5f); o.own = true; dress(o); return o;
}
void mixerOf(PulseBody &o, const PulseBody &was) { o.level = was.level; o.pan = was.pan; o.out = was.out; o.delay = was.delay; o.reverb = was.reverb; }
bool allSent(const FirefliesPatch &p, float PulseBody::*send) { for (int b = 0; b < p.bodies; ++b) if (p.body[size_t(b)].*send < 1) return false; return !p.hand; }   // (a session of the days of one send for the whole group: a new pulse goes with the rest)
} // namespace
FirefliesPatch firefliesByHand(uint32_t seed, uint16_t mask, int root) {
  Rng r(seed); FirefliesPatch p; p.hand = true; p.seed = seed ? seed : 1; p.bodies = 1; p.breath = 0; p.speed = r.in(.7f, 1.1f); p.beats = beatsFor(p.speed); p.object = r.below(PulseObjects); p.open = r.in(.35f, .55f); p.air = .15f; p.swell = .35f;
  for (auto &b : p.body) b.delay = b.reverb = 0; const auto was = p.body[0]; p.body[0] = handBody(p, 0, r); mixerOf(p.body[0], was); firefliesTune(p, 0, mask, root); firefliesCheck(p); return p;
}
void firefliesTune(FirefliesPatch &p, int b, uint16_t mask, int root) { static const int tones[FirefliesMost] = {0, 4, 2, 0, 4, 1, 2, 0}; auto &o = p.body[size_t(b & 7)]; if (o.own) o.note = int8_t(pulseNote(o.note, tones[b & 7], mask, root)); }
const char *firefliesSystemName(const FirefliesPatch &p) { return p.hand ? "BY HAND" : firefliesRecipeName(p.recipe); }
int pulseStep(int note, int steps, uint16_t mask, int root) {
  if (!(mask & 0xfff)) mask = 0xfff; auto in = [&](int n) { return mask >> (((n - root) % 12 + 12) % 12) & 1; };
  int n = note; for (int d = 0; d < 12; ++d) { if (in(note - d)) { n = note - d; break; } if (in(note + d)) { n = note + d; break; } }
  for (int k = std::abs(steps), up = steps < 0 ? -1 : 1; k > 0; --k) do n += up; while (!in(n)); return std::clamp(n, 12, 115);
}
float pulseBeatsOf(int k) { return std::exp2(float(std::clamp(k, 0, PulseBeats - 1) - 2)); }
const char *pulseBeatsName(int k) { static const char *const n[] = {"1/4 BEAT", "1/2 BEAT", "1 BEAT", "2 BEATS", "1 BAR", "2 BARS", "4 BARS", "8 BARS", "16 BARS"}; return n[std::clamp(k, 0, PulseBeats - 1)]; }
const PulseChords &pulseChords(int k) { return chordSets[std::clamp(k, 0, PulseChordSets - 1)]; }
int firefliesRecipes() { return Recipes; }
const char *firefliesRecipeName(int k) { return recipes[std::clamp(k, 0, Recipes - 1)].name; }
int firefliesRecipeFamily(int k) { return recipes[std::clamp(k, 0, Recipes - 1)].family; }
float firefliesRecipeGain(int k) { return k >= 0 && k < int(sizeof levels / sizeof *levels) ? levels[k] : 1.f; }
int firefliesFamilies() { return Families; }
const char *firefliesFamilyName(int k) { static const char *const n[] = {"CLOSE", "SKINS", "CAMPS", "GLASS", "MOUTHS", "MACHINES", "SLOW", "PADS", "RINGS", "OVERDRIVE", "CRUSHED", "FILTERS", "COMBS", "CHORUS", "RUINS"}; return n[std::clamp(k, 0, Families - 1)]; }
std::vector<std::string> firefliesFaults() {
  std::vector<std::string> o; for (const auto &q : recipes) { std::vector<std::string> m; const auto v = voicesOf(q.voices, &m); for (auto &w : m) o.push_back(std::string(q.name) + ": no voice " + w); if (v.size() < 2) o.push_back(std::string(q.name) + ": too few voices");
    for (const char *c = q.agreements; *c; ++c) if (*c - '0' >= PulseAgreements || *c < '0') o.push_back(std::string(q.name) + ": agreement"); for (const char *c = q.nets; *c; ++c) if (*c - '0' >= PulseNets || *c < '0') o.push_back(std::string(q.name) + ": net"); for (const char *c = q.bars; *c; ++c) if (*c - '0' >= PulseBarsMany || *c < '0') o.push_back(std::string(q.name) + ": bars"); for (const char *c = q.chords; *c; ++c) if (*c - 'a' >= PulseChordSets || *c < 'a') o.push_back(std::string(q.name) + ": chords");
    if (!*q.stands || !*q.objects || std::strlen(q.made) != 5) o.push_back(std::string(q.name) + ": instrument"); for (const char *c = q.stands; *c; ++c) if (*c < '1' || *c > '4') o.push_back(std::string(q.name) + ": stands"); for (const char *c = q.objects; *c; ++c) if (*c < '0' || *c - '0' >= PulseObjects) o.push_back(std::string(q.name) + ": object");
    if (q.least < 4 || q.most > FirefliesMost || q.least > q.most) o.push_back(std::string(q.name) + ": pulses"); for (const auto &e : recipes) if (&e < &q && !std::strcmp(e.name, q.name)) o.push_back(std::string(q.name) + ": twice"); } return o;
}
int pulseNote(int near, int degree, uint16_t mask, int root) {
  int pcs[12], n = 0; if (!(mask & 0xfff)) mask = 0xfff; for (int k = 0; k < 12; ++k) if (mask >> k & 1) pcs[n++] = k;
  const int d = ((degree % 7) + 7) % 7; int pc; if (n == 12) { static const int major[] = {0, 2, 3, 5, 7, 8, 10}; pc = major[d]; } else if (n == 7) pc = pcs[d]; else {   // (a scale of another size: its note nearest where the degree lies)
    static const int lies[] = {0, 2, 4, 5, 7, 9, 10}; pc = pcs[0]; for (int k = 0; k < n; ++k) if (std::abs(pcs[k] - lies[d]) < std::abs(pc - lies[d])) pc = pcs[k]; }
  pc = (pc + root) % 12; int o = near - ((near - pc) % 12 + 12) % 12; if (near - o > 6) o += 12; return std::clamp(o, 12, 115);
}
void firefliesVoice(PulseBody &o, int voice) { o.voice = int16_t(std::clamp(voice, 0, pulseTimbres() - 1)); o.stages = pulseTimbre(o.voice).stages; }
bool firefliesSpeedBy(FirefliesPatch &p, float octaves) {
  float strikes = 0; for (int b = 0; b < p.bodies; ++b) { const auto r = pulseRatio(p.agreement, b); strikes += float(r.up) / float(r.down); } const float most = std::min(4.f, PulseStrikesMost / std::max(1.f, strikes)), was = p.speed;
  const float from = std::min(firefliesSpeedOf(p, false, 100), most);   // (where it is: above `most` a group plays at half)
  if (from <= 0) { if (octaves <= 0) return false; p.speed = FirefliesSlowest * std::exp2(octaves); return true; }
  const float to = from * std::exp2(octaves); p.speed = to < FirefliesSlowest ? 0.f : std::min(to, most); return p.speed != was;
}
float firefliesSpeedOf(const FirefliesPatch &p, bool clock, float bpm) { PulseFieldSet s = firefliesField(p, clock, bpm); return PulseField::rateFor(s); }
PulseFieldSet firefliesField(const FirefliesPatch &p, bool clock, float bpm) {
  PulseFieldSet s; s.bodies = p.bodies; s.net = p.net; s.agreement = p.agreement; s.stands = p.stands; for (int b = 0; b < FirefliesMost; ++b) s.drift[size_t(b)] = p.body[size_t(b)].drift; s.pull = p.pull; s.clock = clock; s.rate = clock ? std::clamp(bpm, 20.f, 400.f) / 60 / pulseBeatsOf(p.beats) : p.speed; s.breath = p.breath;
  const float bars = float(PulseBars[std::clamp(p.bars, 0, PulseBarsMany - 1)]), seconds = clock ? bars * 240 / std::clamp(bpm, 20.f, 400.f) : bars * 2; s.breathRounds = std::max(3.f, seconds * PulseField::rateFor(s)); return s;
}
PulseLife firefliesLife(const FirefliesPatch &p, float seconds) {
  PulseField f; f.reset(p.seed); const auto s = firefliesField(p, false, 100); const float dt = std::min(.012f, .02f / std::max(.05f, s.rate)), slow = s.rate < .3f ? .3f / s.rate : 1; seconds = std::max(seconds, std::min(seconds * slow, 400.f)); const float step = slow > 1 ? std::min(.05f, dt * slow * .5f) : dt; PulseLife o; PulseStrike q[24]; int n = 0, run = 0, struck = 0; double at = 0, last = -9; const int steps = int(seconds / step), skip = steps / 12;
  for (int k = 0; k < steps; ++k) { at += double(step) * s.rate; const int c = f.step(s, step, at, q, 24); if (k < skip) continue; ++n; o.strikes += float(c); for (int i = 0; i < c; ++i) { const double when = (k + double(q[i].at)) * step, gap = when - last; if (gap < .025) continue; ++struck; run = gap < .083 ? run + 1 : 0; o.strums += run == 2; last = when; } float in = 0; for (int b = 0; b < p.bodies; ++b) in += f.agree(b); in /= float(p.bodies); o.together += in > .8f; o.apart += in < .45f; o.even += f.pullNow() < -.4f && f.whole() < .3f; }
  o.strums /= float(std::max(1, struck)); o.strikes /= std::max(.001f, float(n) * step); o.together /= float(std::max(1, n)); o.apart /= float(std::max(1, n)); o.even /= float(std::max(1, n)); return o;
}
bool firefliesAlive(const PulseLife &l) { return l.strums < .09f && ((l.together >= .1f && l.apart >= .1f) || (l.even >= .2f && l.even <= .9f)); }
bool firefliesSame(const FirefliesPatch &a, const FirefliesPatch &b) { if (a.bodies != b.bodies) return false; for (int k = 0; k < a.bodies; ++k) if (!(a.body[size_t(k)] == b.body[size_t(k)])) return false; return a.recipe == b.recipe && a.hand == b.hand && a.seed == b.seed && a.net == b.net && a.stands == b.stands && a.object == b.object && a.shape == b.shape && a.memory == b.memory && a.share == b.share && a.third == b.third && a.air == b.air && a.agreement == b.agreement && a.pull == b.pull && a.breath == b.breath && a.bars == b.bars && a.speed == b.speed && a.beats == b.beats && a.colour == b.colour && a.open == b.open && a.bloom == b.bloom && a.chords == b.chords && a.growth == b.growth && a.habit == b.habit && a.swell == b.swell; }

FirefliesPatch firefliesDraw(int &recipe, uint32_t seed) {
  Rng r(seed); if (recipe < 0 || recipe >= Recipes) { const int f = r.below(Families); int n = 0; for (auto &q : recipes) n += q.family == f; int k = r.below(n); recipe = 0; for (int i = 0; i < Recipes; ++i) if (recipes[i].family == f && k-- == 0) recipe = i; }   // (every family as often)
  const auto &q = recipes[recipe]; const auto v = voicesOf(q.voices); FirefliesPatch p; p.recipe = recipe; p.seed = seed ? seed : 1; p.bodies = q.least + r.below(q.most - q.least + 1); const int m = p.bodies;
  for (int b = 0; b < FirefliesMost; ++b) { p.body[size_t(b)] = bodyOf(q, v, b, m, r); const float side = b == 0 ? 0 : (b & 1 ? -1.f : 1.f) * (.25f + .7f * float(b) / float(std::max(2, m - 1))); p.body[size_t(b)].pan = std::clamp(std::round(side * 20) / 20, -.9f, .9f); }
  apart(p); mind(p, q, r); p.chords = std::clamp(q.chords[r.below(int(std::strlen(q.chords)))] - 'a', 0, PulseChordSets - 1); rhythm(p, q, r); alive(p, seed); firefliesCheck(p); return p;
}
void firefliesMixerKept(FirefliesPatch &p, const FirefliesPatch &was) { const bool d = allSent(was, &PulseBody::delay), v = allSent(was, &PulseBody::reverb); for (int b = 0; b < FirefliesMost; ++b) { auto &o = p.body[size_t(b)]; const bool had = b < was.bodies; o.delay = had ? was.body[size_t(b)].delay : d; o.reverb = had ? was.body[size_t(b)].reverb : v; } for (int b = 0; b < was.bodies; ++b) { p.body[size_t(b)].level = was.body[size_t(b)].level; p.body[size_t(b)].out = was.body[size_t(b)].out; if (b >= p.bodies) p.body[size_t(b)].pan = was.body[size_t(b)].pan; } }   // (a pulse the new system does not have rings out where it was)
void firefliesVary(FirefliesPatch &p, uint32_t seed) {
  if (p.hand) { Rng r(seed); p.seed = seed | 1; for (int b = 0; b < p.bodies; ++b) { auto &o = p.body[size_t(b)]; o.tone = std::clamp(o.tone + r.in(-.5f, .5f), -1.f, 1.f); o.length = std::clamp(o.length + r.in(-.2f, .2f), 0.f, 1.f); } p.colour = std::clamp(p.colour + r.in(-.3f, .3f), -1.f, 1.f); p.open = std::clamp(p.open + r.in(-.1f, .1f), 0.f, 1.f); astray(p, seed); return; }   // (by hand: what was chosen stays, its tones move)
  Rng r(seed); const auto &q = recipes[std::clamp(p.recipe, 0, Recipes - 1)]; const auto was = p; p.seed = seed | 1;
  astray(p, seed); if (Rng z(seed ^ 0x5a5au); z.uni() < .5f) alive(p, seed);
  for (int b = 0; b < p.bodies; ++b) { auto &o = p.body[size_t(b)]; o.tone = std::clamp(o.tone + r.in(-.5f, .5f), -1.f, 1.f); o.length = std::clamp(o.length + r.in(-.2f, .2f), 0.f, 1.f); if (r.uni() < .3f) { const auto &t = pulseTimbre(o.voice); o.note = int8_t(std::clamp(int(o.note) + (r.uni() < .5f ? -5 : 7), t.low, t.high)); } }
  // its rhythm as well, as long as it lives; else as it was
  bool lives = false; for (int go = 0; go < 5 && !lives; ++go) {
    auto again = p; Rng z(r.next()); rhythm(again, q, z); p.speed = std::clamp(was.speed * std::exp2(r.in(-.3f, .3f)), std::min(.02f, was.speed), 4.f); p.net = r.uni() < .4f ? again.net : was.net; p.agreement = r.uni() < .5f ? again.agreement : was.agreement; p.stands = r.uni() < .5f ? again.stands : was.stands; p.pull = was.pull; p.bars = again.bars; p.breath = again.breath; for (int b = 0; b < FirefliesMost; ++b) p.body[size_t(b)].drift = again.body[size_t(b)].drift;
    if (go > 2) { p.net = again.net; p.agreement = again.agreement; p.stands = again.stands; p.pull = again.pull; } lives = firefliesAlive(firefliesLife(p));
  }
  if (!lives) { p.speed = was.speed; p.net = was.net; p.agreement = was.agreement; p.stands = was.stands; p.pull = was.pull; p.bars = was.bars; p.breath = was.breath; for (int b = 0; b < FirefliesMost; ++b) p.body[size_t(b)].drift = was.body[size_t(b)].drift; }
  if (r.uni() < .5f) { auto z = p; instrument(z, q, r); p.object = z.object; p.memory = z.memory; p.share = z.share; p.third = z.third; p.air = z.air; } p.shape = std::clamp(p.shape + (p.shape > .05f ? r.in(-.12f, .12f) : 0.f), 0.f, 1.f);
  if (r.uni() < .5f) p.chords = std::clamp(q.chords[r.below(int(std::strlen(q.chords)))] - 'a', 0, PulseChordSets - 1); p.colour = std::clamp(p.colour + r.in(-.3f, .3f), -1.f, 1.f); p.open = std::clamp(p.open + r.in(-.1f, .1f), q.open.lo, std::max(q.open.lo, q.open.hi)); firefliesCheck(p);
}
void firefliesDrawBody(FirefliesPatch &p, int b, uint32_t seed) {
  if (b < 0 || b >= p.bodies) return; if (p.hand) { Rng r(seed); const auto was = p.body[size_t(b)]; auto o = handBody(p, b, r); mixerOf(o, was); o.drift = was.drift; o.own = was.own; p.body[size_t(b)] = o; firefliesCheck(p); return; }
  Rng r(seed); const auto v = voicesOf(recipes[std::clamp(p.recipe, 0, Recipes - 1)].voices); auto &o = p.body[size_t(b)]; const auto was = o;
  for (int go = 0; go < 6; ++go) { o = bodyOf(recipes[std::clamp(p.recipe, 0, Recipes - 1)], v, b, p.bodies, r); if (r.uni() < .35f) { const bool slow = pulseTimbre(was.voice).attack > .05f; for (int k = 0; k < 12; ++k) { const int w = r.below(recipes[std::clamp(p.recipe, 0, Recipes - 1)].family <= FaRings ? Plain : pulseTimbres()); const auto &t = pulseTimbre(w); if ((t.attack > .05f) == slow && t.low <= was.note + 8 && t.high >= was.note - 8) { o.voice = int16_t(w); o.note = int8_t(registerOf(t, .5f, r)); dress(o); break; } } } if (o.voice != was.voice || std::abs(o.note - was.note) > 3) break; }
  o.drift = std::clamp(was.drift + r.in(-.3f, .3f), std::min(-1.f, was.drift), 1.f); mixerOf(o, was); firefliesCheck(p);
}
void firefliesDrawSound(FirefliesPatch &p, uint32_t seed) {
  if (p.hand) { Rng r(seed); for (int b = 0; b < p.bodies; ++b) { auto &o = p.body[size_t(b)]; const auto was = o; o = handBody(p, b, r); mixerOf(o, was); o.drift = was.drift; o.own = was.own; const auto &t = pulseTimbre(o.voice); o.note = was.note; while (o.note < t.low && o.note + 12 <= t.high) o.note = int8_t(o.note + 12); while (o.note > t.high && o.note - 12 >= t.low) o.note = int8_t(o.note - 12); } p.object = r.below(PulseObjects); p.colour = r.in(-.6f, .6f); firefliesCheck(p); return; }   // (its notes stay, in the new voice's octave)
  Rng r(seed); const auto &q = recipes[std::clamp(p.recipe, 0, Recipes - 1)]; const auto v = voicesOf(q.voices); for (int b = 0; b < p.bodies; ++b) { auto &o = p.body[size_t(b)]; const auto was = o; o = bodyOf(q, v, b, p.bodies, r); o.drift = was.drift; mixerOf(o, was); } apart(p); mind(p, q, r); firefliesCheck(p);
}
void firefliesDrawRhythm(FirefliesPatch &p, uint32_t seed) { Rng r(seed); p.seed = seed | 1; if (p.hand) speeds(p, .6f, r); else { rhythm(p, recipes[std::clamp(p.recipe, 0, Recipes - 1)], r); alive(p, seed); } firefliesCheck(p); }
bool firefliesAdd(FirefliesPatch &p, uint32_t seed) {
  if (p.bodies >= FirefliesMost) return false; Rng r(seed); const float d = allSent(p, &PulseBody::delay), v = allSent(p, &PulseBody::reverb);
  if (p.hand) { const int b = p.bodies; auto o = handBody(p, b, r); o.delay = o.reverb = 0; for (int go = 0; go < 12; ++go) { o.drift = r.in(-.35f, .35f); bool near = false; for (int j = 0; j < b; ++j) near |= std::fabs(p.body[size_t(j)].drift - o.drift) < .04f; if (!near) break; } p.body[size_t(b)] = o; ++p.bodies; firefliesCheck(p); return true; }   // (at a speed none of them has; everything else stays)
  const auto &q = recipes[std::clamp(p.recipe, 0, Recipes - 1)]; const auto keep = p.body[size_t(p.bodies)]; auto &o = p.body[size_t(p.bodies)]; ++p.bodies; o = bodyOf(q, voicesOf(q.voices), p.bodies - 1, p.bodies, r); o.drift = r.in(-.3f, .3f); o.pan = keep.pan; o.delay = d; o.reverb = v; apart(p); firefliesCheck(p); return true; }
bool firefliesRemove(FirefliesPatch &p, int b) { if (p.bodies <= FirefliesLeast || b < 0 || b >= p.bodies) return false; std::rotate(p.body.begin() + b, p.body.begin() + b + 1, p.body.begin() + p.bodies); --p.bodies; return true; }   // (it goes to the end, where what it was playing rings out)
void firefliesCheck(FirefliesPatch &p) {
  auto in = [](float &v, float lo, float hi, float other) { v = std::isfinite(v) ? std::clamp(v, lo, hi) : other; }; p.recipe = std::clamp(p.recipe, 0, Recipes - 1); p.bodies = std::clamp(p.bodies, FirefliesLeast, FirefliesMost); p.net = std::clamp(p.net, 0, PulseNets - 1); p.agreement = std::clamp(p.agreement, 0, PulseAgreements - 1); p.bars = std::clamp(p.bars, 0, PulseBarsMany - 1); p.beats = std::clamp(p.beats, 0, PulseBeats - 1); p.chords = std::clamp(p.chords, 0, PulseChordSets - 1);
  in(p.pull, -1, 1, 0); in(p.breath, 0, 1, 1); in(p.speed, 0, 4, 1); if (p.speed < FirefliesSlowest) p.speed = 0; in(p.colour, -1, 1, 0); in(p.open, 0, 1, .35f); in(p.bloom, 0, 1, .8f); p.stands = std::clamp(p.stands, 1, PulseStands); p.object = std::clamp(p.object, 0, PulseObjects - 1); in(p.shape, 0, 1, .6f); in(p.memory, 0, .9f, .3f); in(p.share, 0, 1, .5f); in(p.third, 0, 1, .4f); in(p.air, 0, 1, .3f); p.growth = std::clamp(p.growth, 0, Growths - 1); in(p.habit, 0, 1, 0); in(p.swell, 0, 1, 0);
  for (auto &b : p.body) { b.voice = int16_t(std::clamp<int>(b.voice, 0, pulseTimbres() - 1)); b.note = int8_t(std::clamp<int>(b.note, 20, 108)); in(b.drift, PulseHalt, 1, 0); pulseStagesCheck(b.stages); in(b.tone, -1, 1, 0); in(b.length, 0, 1, .5f); in(b.level, 0, 1, .8f); in(b.pan, -1, 1, 0); in(b.delay, 0, 1, 0); in(b.reverb, 0, 1, 0); if (b.out >= TrackOutValues) b.out = 0; if (!b.seed) b.seed = 1; }
}
} // namespace amalthea
