#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' second sound: the whole group played as one instrument (docs/FIREFLIES.md). A pulse that strikes, strikes an object
// (a string, glass, a bell, a plate), and WHERE THE GROUP STANDS on the ring decides which of its partials ring: partial m is
// as strong as the group's m-th moment, |mean exp(i 2 pi m phase)|. All in one place: every partial. In two opposite camps: the
// even ones, hollow. In three: every third. Scattered: some and not others, others again at the next strike.
// Then MEMORY (what the ring held at earlier strikes lingers), SHARE (colour passed on between pulses that stand together),
// THIRD (two that land together make a longer, third sound of both) and AIR (disagreement widens partials into breath).
//
// All is settled as a note begins: a partial never moves. Everybody's notes draw on one store of sines (GroupSines). No
// allocation. The first sound (fireflies_sound.hpp) knows nothing of this one.
#include "fireflies_sound.hpp"
#include <array>
#include <cstdint>
namespace amalthea {
constexpr int GroupBodies = 8, GroupQuads = 124, GroupQuadsWanted = 56, GroupSines = GroupQuads * 4, GroupPetals = 16;
enum PulseObject : int { PoString, PoGlass, PoBell, PoPlate, PulseObjects };        // (saved by number: append only)
const char *pulseObjectName(int);
struct GroupBody { int voice = 0; uint32_t seed = 1; float tone = 0, length = .5f; };
struct GroupSet {
  int object = PoString; float shape = .6f, memory = .3f, share = .5f, third = .4f, air = .3f, colour = 0, open = .35f;
  uint16_t mask = 0xfff; int root = 0;                                            // the scale: a third sound keeps to it
  std::array<GroupBody, GroupBodies> body{};
};
struct GroupStrike {
  int body = 0, at = 0; float hz = 110, second = 0, strength = 1;
  int bodies = 5; std::array<float, GroupBodies> phase{};                          // where everybody stands, in turns
  float gathered = 0; bool apart = false;                                        // how much they stand as they are asked to; pushed off one another
};
struct GroupSeen {                                                               // for the screen
  std::array<std::array<float, GroupPetals>, GroupBodies> petal{}; std::array<int8_t, GroupBodies> from{-1, -1, -1, -1, -1, -1, -1, -1}; std::array<float, GroupBodies> took{}, air{};
  uint32_t thirds = 0; int8_t thirdA = 0, thirdB = 0;
};
// How much of each sound there is at SHAPE: the first alone at 0, the second alone from .6 on
void groupShares(float shape, float &first, float &second);
// The rule itself: strengths of partials 1 .. n for phases in turns
void groupMoments(const float *phase, int bodies, float *strength, int n);
class PulseGroup {
 public:
  PulseGroup();
  void set(const GroupSet &);
  void strike(const GroupStrike &);
  void quiet();
  void move(int from, int to);                                                    // body `from` is now `to`: its notes, its colour
  bool render(float (*l)[PulseBlock], float (*r)[PulseBlock]);                      // ADDS to each pulse's lane; false: silent
  const GroupSeen &seen() const { return see; }
  int sines() const { return used * 4; }
  uint32_t starved() const { return missed; }                                     // (tests: strikes that found too few sines)
 private:
  typedef float F4 __attribute__((vector_size(16)));
  struct Quad { F4 zr, zi, cr, ci, gain, fall, l, r; bool noise = false; };          // four sines, or four narrow bands of noise
  struct Note { bool on = false; uint8_t body = 0; int8_t with = -1; int many = 0, wait = 0; std::array<uint8_t, 12> quad{}; float attack = .002f, out = 1, outStep = 0; double since = 0; };
  static constexpr int Notes = 72, Bands = 24, Most = 32;
  struct Colour { std::array<float, Bands> band{}; float decay = 0; };              // logarithms
  struct Heard { double at = -9; int body = 0, many = 0; std::array<float, 6> f{}, a{}; };
  Colour colourOf(const GroupBody &, float hz) const;
  void sound(int body, int at, float *f, float *a, int n, float decay, float bend, float attack, float level, float wide, float breath, float band, int with = -1);   // with: half of it is that one's
  float level(const Note &) const; void drop(Note &);
  alignas(16) std::array<Quad, GroupQuads> quads{}; std::array<bool, GroupQuads> taken{}; int used = 0; std::array<Note, Notes> notes{};
  GroupSet s; std::array<float, Most> held{}; std::array<Colour, GroupBodies> now{}; std::array<bool, GroupBodies> known{}; std::array<Heard, 6> last{}; int lastAt = 0;
  double clock = 0, thirdAt = -9; uint32_t chance = 0x1f123bb5u, missed = 0; uint32_t hiss[4]{0x1234567u, 0x89abcdfu, 0x3c6ef372u, 0x5a17c3e9u}; GroupSeen see;
};
} // namespace amalthea
