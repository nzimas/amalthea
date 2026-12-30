#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' rhythm, and nothing of its sound (docs/FIREFLIES.md): up to eight bodies going round, each at its own speed, that
// hear one another. It says when each one strikes and how far it then agrees with those it hears; what is made of that is
// another's business (fireflies_sound.hpp today, any engine tomorrow). No allocation, no clock of its own: it is stepped.
//
// The rule is Kuramoto's, with four things added:
//   - a body has a RATIO (3:2, 4:3 ...): it strikes that many times while it goes round, so bodies in step make a
//     polyrhythm that closes on every round;
//   - pulled, a body also learns the others' speed (as fireflies do), so the agreement is exact and does not lag; let go,
//     it forgets it over some seconds and drifts away;
//   - pulled, a group may STAND in two, three or four camps evenly round the ring instead of in one place;
//   - pushed (a pull below 0), bodies keep clear of each other as far as they can: they interlock, evenly.
// The pull may BREATHE: it comes and goes over some bars. It takes hold above one level and lets go below a lower one.
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
namespace amalthea {
constexpr int FirefliesMost = 8, FirefliesLeast = 1;
enum PulseNet : int { PnAll, PnRing, PnCamps, PnLeader, PnUneven, PnChain, PulseNets };        // who hears whom (saved by number: append only)
const char *pulseNetName(int);
float pulseHears(int net, int bodies, int who, int whom);                               // 0: not at all .. 1
constexpr int PulseStands = 4; const char *pulseStandName(int stands);   // 1 .. PulseStands
constexpr int PulseAgreements = 10;                                                        // the ratios a group agrees on, simple to rich (append only)
struct PulseRatio { uint8_t up = 1, down = 1; };
const char *pulseAgreementName(int);
PulseRatio pulseRatio(int agreement, int body);

constexpr float PulseHalt = -8;             // a drift of this or less: the body stands still, and nobody hears it
struct PulseFieldSet {
  int bodies = 5, net = PnAll, agreement = 0;
  int stands = 1;                           // pulled, they gather in one place on the ring, or in two, three, four, evenly
  std::array<float, FirefliesMost> drift{};    // each body's own speed against the group's, in octaves
  float rate = 1;                           // rounds a second (CLOCK: a round is `round` beats of the tempo)
  float pull = 0;                           // -1 pushed apart .. 0 each for itself .. 1 one body
  bool clock = false;                       // held to a beat from outside: `beat` moves on, and the bodies hear it as well
  float breath = 0;                         // how far the pull lets go when it breathes out (0: it does not breathe)
  float breathRounds = 32;                  // a breath's length
  bool still = false;                       // the breath stands (FREEZE)
};
// What was played, kept: a strike, and how the group stood. A run of them that ends as it began is a loop (FREEZE).
struct PulseEvent { double at = 0; uint8_t body = 0, chord = 0; int8_t move = -1; bool with = false, apart = false; float agree = 0, soft = 0, whole = 0, struck = 1; std::array<float, FirefliesMost> phase{}; int8_t up = 0, tone = -1; };   // at: in rounds; up: thirds its motif stands off its note (GROWTH); tone: the degree HABIT gave it, -1 none
constexpr int PulseLoopMost = 192, PulseHistory = 768;
struct PulseLoop { uint32_t id = 0, serial = 0; double length = 0; float rate = 1; uint8_t mask = 0; int many = 0; std::array<PulseEvent, PulseLoopMost> event{}; };   // id 0: none; rate: how much of the group's speed it goes at; mask: the bodies in it
uint32_t pulseLoopId();                     // another
void pulseLoopWithout(PulseLoop &, int body);   // that body taken out, those after it one place nearer
// The last stretch of `n` strikes that comes round to where it began, 2 to 16 rounds; whole: a length in whole rounds (CLOCK). false: none yet
bool pulseLoopFind(const PulseEvent *past, int n, int bodies, bool whole, PulseLoop &out);
struct PulseStrike { uint8_t body = 0; float at = 0; float agree = 0, whole = 0; uint32_t turn = 0; };   // at: 0 .. 1 of the step; agree: with those it hears; whole: the entire group; turn: its rounds so far
template <class A> void pulseMoved(A &a, int from, int to) { const auto b = a.begin(); if (from < to) std::rotate(b + from, b + from + 1, b + to + 1); else std::rotate(b + to, b + from, b + from + 1); }   // body `from` is now `to`, those between move over
class PulseField {
 public:
  void move(int from, int to) { pulseMoved(at, from, to); pulseMoved(learnt, from, to); pulseMoved(agrees, from, to); pulseMoved(speed, from, to); pulseMoved(turns, from, to); pulseMoved(ratio, from, to); pulseMoved(sub, from, to); }
  void reset(uint32_t seed);                // every body somewhere else
  void scatter(uint32_t seed);              // thrown about; what they had learnt of one another is forgotten
  void align();                             // all of them at the top of the round (CLOCK: on PLAY)
  // `seconds` on; the strikes in between, in the order they fall. beat: the outside round's place (CLOCK), in rounds, at the end of the step.
  int step(const PulseFieldSet &, float seconds, double beat, PulseStrike *out, int room);
  void place(int b, float to) { at[size_t(b)] = to; sub[size_t(b)] = int(to * float(ratio[size_t(b)].up)); }
  float phase(int b) const { return float(at[size_t(b)] - double(int64_t(at[size_t(b)]))); }
  float agree(int b) const { return agrees[size_t(b)]; }
  float whole() const { return order; }     // 0 .. 1: how much they stand as asked
  float pullNow() const { return pulled; }  // after the breath
  bool holds() const { return held; }
  float rateOf(int b) const { return speed[size_t(b)]; }
  static float rateFor(const PulseFieldSet &);    // `rate`, halved until the whole group strikes no more than PulseStrikesMost a second
 private:
  std::array<double, FirefliesMost> at{}; std::array<float, FirefliesMost> learnt{}, agrees{}, speed{}; std::array<uint32_t, FirefliesMost> turns{};
  std::array<PulseRatio, FirefliesMost> ratio{}; std::array<int, FirefliesMost> sub{}; int had = -1;
  float order = 0, pulled = 0; double breathAt = 0; bool held = false;
  uint32_t chance = 1;
};
constexpr float PulseStrikesMost = 11;      // (faster than this a group is a ratchet)
} // namespace amalthea
