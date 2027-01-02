#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's one-bit sounds and its prepared strings (docs/SEANCE.md).
#include "seance_electron.hpp"
#include <string>
#include <utility>
#include <vector>
namespace amalthea::seance_make {
// One bit: a wire is on or off, there is no loudness and no shape. Everything is a list of exact times, so nothing is folded back at 44.1 kHz
using Ons = std::vector<std::pair<double, double>>;                      // from, to: seconds, in order
void bitTone(Ons &, double at, double seconds, double hz, float duty);   // begins on an edge, ends after a whole period
void bitNoise(Ons &, double at, double seconds, float odds, uint32_t seed, bool clicks);   // odds: at every tick of a 44.1 kHz clock, that it turns round, or that it clicks
Ons oneWire(std::vector<Ons>);                                           // several on the same wire: on, if any is
struct Cone { float pan = 0, level = 1, late = 0, low = 150, high = 11000, bump = .5f; bool operator==(const Cone &o) const { return pan == o.pan && level == o.level && late == o.late && low == o.low && high == o.high && bump == o.bump; } static Cone draw(Dice &, float pan); };   // a small bare loudspeaker
struct BitLine { Ons on; Cone cone; };
std::shared_ptr<const SeanceSound> bits(std::vector<BitLine>, float seconds, const std::string &set = "ONE BIT");
// A string with something in it
enum Prepared : int { PrBolt, PrScrew, PrRubber, PrNut, PrPlain, Preparations };
float preparedSeconds(int what, float hz, bool free);   // how long that is, without making it
std::shared_ptr<const SeanceSound> prepared(int what, float hz, uint32_t seed, bool free = true);   // free: the string that nothing touches is struck too
}
