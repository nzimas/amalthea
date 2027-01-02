// SPDX-License-Identifier: GPL-3.0-or-later
// Phrases that come round unchanged, and how many layers a piece has (docs/SEANCE.md, "Phrases, players and leading notes").
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <set>
#include <vector>
namespace amalthea::seance_phrases {
struct Note { double at = 0; int key = 0, lane = 0; bool aside = false; };   // aside: goes with the others when they change, but is not heard as a note of its own (too quiet, or a long note going on)
// key: what it is, a pitch or a sound; lane: who plays it. In order of time
struct Stuck { double from = 0, to = 0, turn = 0; int lane = -1, heard = 0; std::array<int, 4> keys{}; double long_() const { return to - from; } };   // turn: from where on it has been heard often enough
constexpr double Brief = .35;   // four notes within less than this are a texture, not a phrase
// What has no pitch is told by its sound, its speed and where in it it begins: by the second in a long recording, whose words are not one another, by the quarter in a short one
inline int unpitched(int sound, float rate, float start, double length) { return 1000 + sound * 8192 + std::clamp(int(std::lround(12 * std::log2(std::max(.01f, rate)))) + 48, 0, 96) * 80 + std::clamp(length > 6 ? int(start * length) : int(start * 3.99f), 0, 79); }
inline bool plain(const std::array<int, 4> &g) { return g[0] == g[1] && g[1] == g[2] && g[2] == g[3]; }
inline double lean(const std::array<int, 4> &g) { return .75 + .5 * double((uint32_t(g[0]) * 31u + uint32_t(g[1]) * 17u + uint32_t(g[2]) * 7u + uint32_t(g[3])) % 16u) / 16; }   // not all notes of a pattern at once
// The phrase of four notes that goes on longest, among everybody's notes (lane -1) or one player's. Three hearings are free; so is any number of them within `most` seconds;
// what has been away for longer than `away` has come back, which is another thing
template <class Skip> Stuck stuck(const std::vector<Note> &v, double most, double away, Skip skip) {
  std::set<int> lanes{-1}; for (const auto &n : v) lanes.insert(n.lane); if (lanes.size() == 2) lanes.erase(-1); Stuck best;
  for (int lane : lanes) {
    std::vector<Note> s; for (const auto &n : v) if (lane < 0 || n.lane == lane) s.push_back(n);
    for (size_t a = 0; a < s.size();) { size_t b = a + 1; while (b < s.size() && s[b].at < s[a].at + .045) ++b; std::sort(s.begin() + long(a), s.begin() + long(b), [](const Note &x, const Note &y) { return x.key < y.key; }); a = b; }   // (what sounds together has no order)
    struct Run { double from = 0, last = -999, turn = 0, to = 0; int heard = 0; }; std::map<std::array<int, 4>, Run> runs;
    for (size_t k = 0; k + 3 < s.size(); ++k) { const std::array<int, 4> g{{s[k].key, s[k + 1].key, s[k + 2].key, s[k + 3].key}}; if (plain(g) || s[k + 3].at - s[k].at < Brief) continue; auto &r = runs[g]; const double at = s[k].at;
      if (at - r.last > away) r = {at, at, 0, at, 1}; else { if (at < r.to) continue; ++r.heard; r.last = at; if (!r.turn && r.heard > 3 && at - r.from > most * lean(g)) r.turn = at; }
      r.to = s[k + 3].at; if (r.turn && r.to - r.from > best.long_() && !skip(lane, g, r.from)) best = {r.from, r.to, r.turn, lane, r.heard, g}; }
  }
  return best;
}
// What has been heard often enough goes on changed: one note of it at a time, and all there is of that note in any octave, from then on, so that what sounded together still does.
// fits: is this pitch the piece's; change(k, by): note k is moved by so many semitones, and this is what it is now
template <class Dice, class Fits, class Change> int renew(std::vector<Note> &v, double most, double away, Dice d, Fits fits, Change change) {
  struct Run { double from = 0, last = -999, to = 0; int heard = 0; }; struct Stream { std::vector<Note> four; std::map<std::array<int, 4>, Run> runs; }; std::map<int, Stream> streams; std::array<int, 12> by{}; std::map<int, int> other, image; std::map<int, double> left; double last = -99, longest = 0; int done = 0; std::array<int, 4> stuck_{}; bool is = false;   // by: how far each pitch class has moved by now
  auto pcOf = [](int k) { return ((k % 12) + 12) % 12; }; auto now = [&](int k) { return k < 1000 ? k + by[size_t(pcOf(k))] : k; };
  for (size_t a = 0; a < v.size();) {
    size_t b = a + 1; while (b < v.size() && v[b].at < v[a].at + .045) ++b; for (size_t k = a; k < b; ++k) { const int m = v[k].key < 1000 ? by[size_t(pcOf(v[k].key))] : other.count(v[k].key) ? other[v[k].key] : 0; const int was = v[k].key; if (m) v[k].key = change(k, m); if (was >= 1000) image[was] = v[k].key; }
    std::vector<Note> g(v.begin() + long(a), v.begin() + long(b)); std::sort(g.begin(), g.end(), [](const Note &x, const Note &y) { return x.key < y.key; });
    for (const auto &n : g) for (int lane : {-1, n.lane}) { if (n.aside) break; auto &q = streams[lane]; q.four.push_back(n); if (q.four.size() > 4) q.four.erase(q.four.begin()); if (q.four.size() < 4) continue; const auto &f = q.four; const std::array<int, 4> id{{f[0].key, f[1].key, f[2].key, f[3].key}}; if (plain(id) || f[3].at - f[0].at < Brief) continue; auto &r = q.runs[id]; const double at = f[0].at;
      if (at - r.last > away) r = {at, at, f[3].at, 1}; else if (at >= r.to) { ++r.heard; r.last = at; r.to = f[3].at; if (r.heard > 2 && at - r.from > most * .6 * lean(id) && at - r.from > longest) { is = true; stuck_ = id; longest = at - r.from; } } }   // (sooner than is asked for: what is changed here is heard with the next time round)
    const double t = v[a].at; a = b; if (!is || t - last < 2.2) continue; last = t; ++done; is = false; longest = 0;   // (of those that wait, the one that has gone on longest)
    std::vector<int> of; for (int k : stuck_) if (std::find(of.begin(), of.end(), k) == of.end()) of.push_back(k); d.shuffle(of); const int key = of[0], pc = pcOf(key);
    if (key >= 1000) { const int m = (d.chance(.5f) ? 1 : -1) * (2 + d.below(4)); for (const auto &q : image) if (q.second == key) { int &o = other[q.first]; o += o + m > 9 ? m - 12 : o + m < -9 ? m + 12 : m; } continue; }
    std::array<int, 12> there{}; int all = 0; for (size_t k = b; k < v.size() && v[k].at < t + 18; ++k) if (v[k].key < 1000) { ++there[size_t(pcOf(now(v[k].key)))]; ++all; } float best = 99; int to = 0; for (int m = -6; m <= 6; ++m) { if (!m) continue; const int q = pcOf(pc + m); int rubs = 0; for (int x = 0; x < 12; ++x) if (const int z = std::min((x - q + 12) % 12, (q - x + 12) % 12); z == 1 && x != pc) rubs += there[size_t(x)];
      const float cost = .05f * float(std::abs(m)) + (fits(key + m) ? 0 : .35f) + .9f * float(rubs) / float(std::max(1, all)) + (there[size_t(q)] ? .45f + float(there[size_t(q)]) / float(std::max(1, all)) : 0) + (left.count(q) && t - left[q] < 50 ? .4f : 0) + d.u(0, .22f); if (cost < best) { best = cost; to = m; } }
    left[pc] = t; for (int x = 0; x < 12; ++x) if (pcOf(x + by[size_t(x)]) == pc) { by[size_t(x)] += to; if (by[size_t(x)] > 7) by[size_t(x)] -= 12; if (by[size_t(x)] < -7) by[size_t(x)] += 12; } }
  return done;
}
// How much is going on. who: a player and what it does; layers: how many of them are heard within ten seconds, on the average; alone: the share of the piece in which it is one only;
// joins: how many come in for the first time after the first fifth, and when the last of them does (0 .. 1)
struct Texture { float layers = 0, alone = 0, last = 0; int joins = 0; };
struct Sounds { double at = 0, until = 0; int who = 0; };
inline Texture texture(const std::vector<Sounds> &v, double T) {
  Texture t; if (T < 20 || v.empty()) return t; std::map<int, double> first; for (const auto &e : v) { auto q = first.find(e.who); if (q == first.end()) first[e.who] = e.at; else q->second = std::min(q->second, e.at); } for (const auto &q : first) if (q.second > T * .2) { ++t.joins; t.last = std::max(t.last, float(q.second / T)); }
  int n = 0; for (double x = 0; x + 10 <= T; x += 5) { std::set<int> who; for (const auto &e : v) if (e.at < x + 10 && e.until > x) who.insert(e.who); t.layers += float(who.size()); t.alone += who.size() < 2; ++n; } if (n) { t.layers /= float(n); t.alone /= float(n); } return t;
}
}
