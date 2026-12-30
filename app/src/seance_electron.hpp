#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's electronic sounds (docs/SEANCE.md): made from a seed by processes that change by themselves, for the same voices that
// play the recordings. Every one is measured after it is made: what is silent, all hiss, all one thing or a siren is made again otherwise.
// Nothing glides: a pitch is held, or is another one.
#include "seance.hpp"
#include <cmath>
#include <memory>
#include <string>
#include <vector>
namespace amalthea::seance_make {
struct Dice {   // (as seance_plan.cpp's)
  uint64_t s; std::vector<uint32_t> twist; uint32_t count = 0;   // twist: a descendant: throws as its parent did, but for a few of the first throws, others at each generation
  explicit Dice(uint32_t seed) : s(seed * 0x9e3779b97f4a7c15ull + 0x632be59bd9b4e019ull) {}
  uint32_t next() { s += 0x9e3779b97f4a7c15ull; uint64_t z = s; z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull; z = (z ^ z >> 27) * 0x94d049bb133111ebull; uint32_t v = uint32_t((z ^ z >> 31) >> 32); if (!twist.empty() && count < 600) { ++count; for (uint32_t t : twist) { uint32_t h = (t ^ count * 2654435761u) * 1597334677u; h ^= h >> 15; h *= 2246822519u; h ^= h >> 13; if (h % 100 < 9) v = h * 3266489917u; } } return v; }
  float u(float a = 0, float b = 1) { return a + (b - a) * float(next()) / 4294967296.f; }
  int below(int n) { return n < 2 ? 0 : int(next() % uint32_t(n)); }
  bool chance(float p) { return u() < p; }
  float gap(float mean) { return -std::log(1 - u() * .9999f) * mean; }                                  // between events that know nothing of each other
  float ex(float a, float b) { return a * std::pow(b / a, u()); }                                        // even over the octaves
  float bell() { return u(-1, 1) + u(-1, 1) + u(-1, 1); }                                                // about nought, -3 .. 3
  template <class T> const T &of(const std::vector<T> &v) { return v[size_t(below(int(v.size())))]; }
  template <class T> void shuffle(std::vector<T> &v) { for (size_t k = v.size(); k > 1; --k) std::swap(v[k - 1], v[size_t(below(int(k)))]); }
};
struct Tuning { std::vector<float> hz; float near(float f) const; };   // the piece's pitches, low to high: a chord over the octaves, a spectrum, or a scale that has no octaves
enum Process : int { EpWave, EpLattice, EpCrossed, EpLoop, EpCells, EpPulses, EpWavesets, EpAvalanche, EpOrders, EpMutant, EpPartials, EpBands, EpOrbit, EpCircuit, EpFolded, EpHavoc, EpRing, Processes };
const char *processName(int);
struct Trait { float peak = 0, rms = 0, silent = 0, flat = 0, change = 0, siren = 0, bright = 0; float fault() const; };   // fault: 0 none, over 1 not to be used
Trait measureTrait(const std::vector<float> &stereo);
// a process of its own for so many seconds. `on`: a sound to be worked on (WAVESETS takes any), or none
std::shared_ptr<const SeanceSound> electron(int process, uint32_t seed, float seconds, const Tuning &, const SeanceSound *on = nullptr, Trait *said = nullptr, const std::vector<uint32_t> &twist = {});
std::shared_ptr<const SeanceSound> borrowed(uint32_t seed, float seconds, const SeanceSound &body, const SeanceSound &nerves);   // the first sound, its spectrum changing as the second's does
std::shared_ptr<const SeanceSound> asSound(std::vector<float> &stereo, const std::string &set, const std::string &name, bool pitched = false);   // levelled, no faster than it can fade, its spectrum measured
std::vector<float> samplesOf(const SeanceSound &);
}
