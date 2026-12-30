// SPDX-License-Identifier: GPL-3.0-or-later
// What keeps a pattern alive without throwing it about (habits.hpp), and where it is used: GROWTH, HABIT and SWELL in FIREFLIES, the
// smooth dynamics and the learnt changes in DRUMATIC, LEARNS and the same dynamics in VAULT. Old sessions play as they did.
// habits_tests parts | fireflies | drumatic | vault
#include "morphine_waves.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "fireflies.hpp"
#include "fireflies_engine.hpp"
#include "habits.hpp"
#include "rhythm_feel.hpp"
#include "vault.hpp"
#include "vault_seq.hpp"
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>
using namespace amalthea;
static int failed = 0;
static void check(bool ok, const std::string &what) { if (!ok) { ++failed; std::printf("FAIL %s\n", what.c_str()); } }
struct Folder { std::string at; explicit Folder(const char *n) : at((std::filesystem::temp_directory_path() / (std::string("amalthea-habits-") + n + std::to_string(getpid()))).string()) { std::filesystem::remove_all(at); } ~Folder() { std::filesystem::remove_all(at); }
  // every file in it, line by line: `turn` answers the line as it would have been before
  int older(std::string (*turn)(const std::string &)) const { int n = 0; for (const auto &f : std::filesystem::recursive_directory_iterator(at)) if (f.is_regular_file()) { std::ifstream i(f.path(), std::ios::binary); std::stringstream all; all << i.rdbuf(); i.close(); const std::string was = all.str(); std::string line, out; const int before = n; for (std::istringstream l(was); std::getline(l, line);) { const auto t = turn(line); if (t != line) ++n; if (t != "\n") out += t + '\n'; } if (n > before) std::ofstream(f.path(), std::ios::binary) << out; } return n; } };

static void parts() {
  float step = 0, lo = 1, hi = -1; for (int i = 1; i < 8000; ++i) { const float a = swell(7, (i - 1) * .01), b = swell(7, i * .01); step = std::max(step, std::fabs(b - a)); lo = std::min(lo, b); hi = std::max(hi, b); }
  check(step < .06f, "it moves smoothly: " + std::to_string(step)); check(lo < -.5f && hi > .5f, "and goes somewhere"); check(std::fabs(swell(9, 1.37, 6) - swell(9, 7.37, 6)) < 1e-5f, "it comes round");
  for (int s = 0; s < 64; ++s) { const float v = swellHit(5, s, .7f, 1); check(v <= .7f && v > .25f, "a hit gives way, and is still heard"); check(swellHit(5, s, .7f, 0) == .7f, "at nothing it is as it was"); } check(swellHit(5, 32, .7f, 1) == .7f, "a bar's first beat stands");
  Habit<4> h; check(h.next(.5f) == -1, "nothing heard, nothing said"); for (int k = 0; k < 40; ++k) h.learn(k % 3); for (float u : {.01f, .5f, .99f}) check(h.next(u) == 1, "0 1 2 0 1 2 0: then 1");
  std::set<std::string> faces; for (int g = 1; g < Growths; ++g) { std::string f; int most = 0; for (int a = 0; a < GrowthAges; ++a) { const auto l = growthLine(g, a), m = growthLine(g, a); check(l.many >= 1 && l.many <= int(l.step.size()), "a motif has notes"); most = std::max(most, l.many); for (int k = 0; k < l.many; ++k) { check(l.step[size_t(k)].up >= -1 && l.step[size_t(k)].up <= 3 && l.step[size_t(k)].up == m.step[size_t(k)].up, "it stays near its note"); if (a == 4) f += char('a' + l.step[size_t(k)].up + 1); } } check(growthLine(g, 0).many <= 2 && most >= 5, std::string(growthName(g)) + " grows: " + std::to_string(most)); faces.insert(f); }
  check(int(faces.size()) == Growths - 1, "each rule its own");
  // a rhythm's changes are learnt from it: fewer where it always hits than where it goes both ways
  FeelTurns a; int lostSure = 0, lostEither = 0; for (int k = 0; k < 40000; ++k) { lostSure += !a.flip(true, .5f, 0); const bool hit = habitStir(uint32_t(k)) & 1; if (hit) lostEither += !a.flip(true, .5f, 1); else a.flip(false, .5f, 1); } check(lostSure * 2 < lostEither * 2 * 2 && lostSure < lostEither * 2, "a sure hit is dropped less"); std::printf("dropped: %.1f%% where it always hits, %.1f%% where it may\n", lostSure / 400., lostEither / 200.);
  FeelTurns z; for (int k = 0; k < 2000; ++k) { const bool hit = k % 3 == 0; check(z.flip(hit, 0, 2) == hit, "COMPLEXITY 0 plays the rhythm strictly"); }
}

struct Strike { int block, body, note; float velocity; bool operator==(const Strike &o) const { return block == o.block && body == o.body && note == o.note && velocity == o.velocity; } };
static std::vector<Strike> group(const FirefliesPatch &p, double seconds) { static float l[FirefliesMost][PulseBlock], r[FirefliesMost][PulseBlock]; FirefliesEngine e; FirefliesKey key; key.mask = scaleMask(2); e.set(p, key, false, 120); e.start(); std::vector<Strike> o; for (int b = 0; b < int(seconds * 44100 / PulseBlock); ++b) { e.block(l, r); FirefliesPlayed s[24]; const int m = e.struck(s, 24); for (int k = 0; k < m; ++k) o.push_back({b, s[k].body, s[k].note, s[k].velocity}); } return o; }
static std::string noAlive(const std::string &l) { return l.rfind("alive ", 0) == 0 ? "\n" : l; }
static void fireflies() {
  const uint16_t mask = scaleMask(2); int grown = 0, habits = 0; for (uint32_t s = 1; s <= 80; ++s) { int k = int(s) % firefliesRecipes(); const auto p = firefliesDraw(k, s); grown += p.growth > 0; habits += p.habit > 0; check(p.swell > 0 && p.growth < Growths, "a draw has them"); } check(grown > 40 && grown < 78 && habits > 40 && habits < 78, "most draws grow, most have habits");
  int moved = 0, learnt = 0, soft = 0, asked = 0; for (int r = 3; r < firefliesRecipes(); r += 23) {
    auto p = firefliesDraw(r, 77u + uint32_t(r)); p.speed = std::max(p.speed, .6f); p.growth = 0; p.habit = p.swell = 0; const auto plain = group(p, 24); check(plain == group(p, 24), "the same patch plays the same"); if (plain.size() < 12) continue; ++asked;
    auto when = [&](const std::vector<Strike> &x) { if (x.size() != plain.size()) return false; for (size_t i = 0; i < x.size(); ++i) if (x[i].block != plain[i].block || x[i].body != plain[i].body) return false; return true; };
    auto notes = [&](const std::vector<Strike> &x) { int n = 0; for (size_t i = 0; i < std::min(x.size(), plain.size()); ++i) n += x[i].note != plain[i].note; return n; };
    auto inKey = [&](const std::vector<Strike> &x) { for (const auto &q : x) if (!(mask >> (q.note % 12) & 1)) return false; return true; };
    auto g = p; g.growth = 1 + r % (Growths - 1); const auto a = group(g, 24); check(when(a) && inKey(a), std::string(firefliesRecipeName(r)) + ": GROWTH leaves the rhythm and the key"); moved += notes(a) > 0;
    auto h = p; h.habit = 1; const auto b = group(h, 24); check(when(b) && inKey(b), std::string(firefliesRecipeName(r)) + ": so does HABIT"); learnt += notes(b) > 0;
    auto w = p; w.swell = 1; const auto c = group(w, 24); check(when(c) && notes(c) == 0, std::string(firefliesRecipeName(r)) + ": SWELL moves only how hard"); double was = 0, is = 0; for (size_t i = 0; i < c.size(); ++i) { was += plain[i].velocity; is += c[i].velocity; } soft += is < was * .95;
  }
  std::printf("of %d: GROWTH heard in %d, HABIT in %d, SWELL in %d\n", asked, moved, learnt, soft); check(asked >= 5 && moved * 4 >= asked * 3 && learnt * 2 >= asked && soft == asked, "they are heard");
  FirefliesState t, o; firefliesBlank(t, 4); int nine = 9; t.patch = firefliesDraw(nine, 9); t.patch.growth = 4; t.patch.habit = .5f; t.patch.swell = .25f; Folder f("fireflies"); std::string err; check(saveFireflies(t, f.at, 0, err) && loadFireflies(o, f.at, 0, err), "a session " + err); check(o.patch.growth == 4 && std::fabs(o.patch.habit - .5f) < 1e-4f && std::fabs(o.patch.swell - .25f) < 1e-4f, "keeps them");
  check(f.older(noAlive) > 0 && loadFireflies(o, f.at, 0, err), "an older session loads " + err); check(!o.patch.growth && o.patch.habit == 0 && o.patch.swell == 0, "and plays as it did");
}

static std::vector<float> row(int engine, int swell, int draw) {   // two seconds of a row, played as DRUMATIC plays it
  Editor e; e.splash = false; e.entropy = 0x77u; e.openDrumatic(); auto &d = *e.drumatic; if (engine) drumaticSetRowEngine(d, 0, engine, 4242); e.action(Action::ShiftDown); for (int k = 0; k < draw; ++k) e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); d.tempo = 120; d.row[0].feel.swell = int16_t(swell); d.row[0].feel.complexity = 0; e.action(Action::Play);
  DrumaticAudio a; a.activate(true); std::array<std::shared_ptr<HolosRack>, DrumaticRows> racks{}; if (d.row[0].seed) racks[0] = HolosRack::make(d.row[0].hol, d.root, d.scale, 1); a.submit(d, racks); do { usleep(1000); a.report(d); } while (a.making()); a.submit(d, racks); std::vector<float> o(4 * 88200); for (size_t i = 0; i + 128 <= o.size(); i += 128) a.render(o.data() + i, 64); return o;
}
static std::string noSwell(const std::string &l) { const auto at = l.rfind(" 2 500"); return at != std::string::npos && at + 6 == l.size() ? l.substr(0, at + 2) : l; }
static void drumatic() {
  for (int engine = 0; engine < DrumaticEngines; ++engine) { int moves = 0; for (int draw = 0; draw < 6; ++draw) { const auto a = row(engine, 0, draw), b = row(engine, 1000, draw); double pa = 0, pb = 0; bool other = false; double far = 0; const size_t w = 4410 * 2; for (size_t i = 0; i + w <= a.size(); i += w) { double x = 1e-7, y = 1e-7; for (size_t j = i; j < i + w; ++j) { x += double(a[j]) * a[j]; y += double(b[j]) * b[j]; } if (x > 1) far = std::max(far, std::fabs(10 * std::log10(y / x))); } for (size_t i = 0; i < a.size(); ++i) { pa += double(a[i]) * a[i]; pb += double(b[i]) * b[i]; other |= a[i] != b[i]; } std::printf("%s: %.1f dB with all of it, one moment by %.1f\n", drumaticEngineName(engine), 10 * std::log10((pb + 1e-12) / (pa + 1e-12)), far); check(pa > 0, "it plays"); moves += other && far > 1; check(pb > pa * .1, std::string(drumaticEngineName(engine)) + ": and none is lost"); } check(moves >= 3, std::string(drumaticEngineName(engine)) + ": its hits rise and fall, " + std::to_string(moves) + " of 6"); }
  Editor e; e.splash = false; e.entropy = 0x99u; e.openDrumatic(); auto &d = *e.drumatic; Folder f("drumatic"); std::string err; DrumaticState o; LifebloodSession net; d.row[0].feel.swell = 500;
  check(saveDrumatic(d, *e.drumaticLifeblood, f.at, 0, err) && loadDrumatic(o, net, f.at, 0, err), "a session " + err); check(o.row[0].feel == d.row[0].feel, "keeps how far they rise and fall");
  check(f.older(noSwell) > 0 && loadDrumatic(o, net, f.at, 0, err), "an older session loads " + err); check(o.row[0].feel.swell == 0 && o.row[0].feel.density == d.row[0].feel.density && o.row[0].feel.complexity == d.row[0].feel.complexity, "every hit as hard as it was");
}

static std::string noSeqSwell(const std::string &l) { return l.rfind("seqswell ", 0) == 0 ? "\n" : l; }
static void vault() {
  int other = 0, all = 0, drawn = 0, breathing = 0;
  for (uint32_t s = 1; s <= 120; ++s) {
    VaultSeq q; vaultSeqDraw(q, 0, 0, VaAll, s); drawn += q.how == VhLearn; check(q.swell == 1, "a draw has the smooth dynamics"); if (q.scope == VqChords || q.scope == VqDrone) continue;
    q.rhythmVary = 0; auto plain = q; plain.swell = 0; auto still = plain; still.pitchVary = 0; q.how = plain.how = VhLearn; q.pitchVary = plain.pitchVary = 70; q.pitchEvery = plain.pitchEvery = 1;
    std::set<int> has; for (int c = 0; c < 8; ++c) { VaultSeqPart p; vaultSeqPart(still, 1, 0, c, p); for (int i = 0; i < p.notes; ++i) has.insert(p.note[size_t(i)].note % 12); }
    bool changed = false, breath = false, foreign = false; for (int c = 0; c < 8; ++c) { VaultSeqPart a, b, h; vaultSeqPart(plain, 1, 0, c, a); vaultSeqPart(q, 1, 0, c, b); vaultSeqPart(still, 1, 0, c, h); check(a.notes == b.notes, "the rhythm stays, " + std::to_string(s) + ": " + std::to_string(a.notes) + " and " + std::to_string(b.notes)); for (int i = 0; i < std::min({a.notes, b.notes, h.notes}); ++i) { const auto &x = a.note[size_t(i)], &y = b.note[size_t(i)], &z = h.note[size_t(i)]; check(x.note == y.note && x.at == y.at && x.length == y.length, "how hard is all the dynamics move"); breath |= x.velocity != y.velocity; changed |= x.note != z.note; foreign |= !has.count(x.note % 12) && !(scaleMask(1) >> (x.note % 12) & 1); } }
    ++all; other += changed; breathing += breath; if (q.harmony == 0) check(!foreign, "LEARNS plays the line's own notes, " + std::to_string(s));
  }
  std::printf("LEARNS changed %d of %d lines, drawn in %d of 120, dynamics heard in %d\n", other, all, drawn, breathing); check(other * 2 > all && drawn > 8 && drawn < 70 && breathing * 10 >= all * 9, "both are heard");
  Editor e; e.splash = false; e.entropy = 0x5u; e.page = Page::Appliances; e.openVault(); e.action(Action::Enter); auto &v = *e.vault; VaultState o; vaultSeqDraw(v.seq, 0, 0, VaAll, 5); v.seq.how = VhLearn; Folder f("vault"); std::string err; check(saveVault(v, f.at, 0, err) && loadVault(o, f.at, 0, err), "a session " + err); check(o.seq.how == VhLearn && o.seq.swell == 1, "keeps them"); check(f.older(noSeqSwell) > 0 && loadVault(o, f.at, 0, err) && o.seq.swell == 0, "an older session plays as it did " + err);
}
int main(int argc, char **argv) {
  const std::string part = argc > 1 ? argv[1] : "parts"; if (part == "parts") parts(); else if (part == "fireflies") fireflies(); else if (part == "drumatic") drumatic(); else if (part == "vault") vault(); else return 2;
  std::printf("habits %s: %s\n", part.c_str(), failed ? "FAILED" : "ok"); return failed ? 1 : 0;
}
