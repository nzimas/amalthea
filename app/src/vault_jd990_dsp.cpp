// SPDX-License-Identifier: GPL-3.0-or-later
// The JD-990's sound: Roland's own system on its machine (vault_jd990_core.*), played as it is from outside. Notes, pedals and controllers come to
// it as MIDI at a cable's speed, and so do its controls: as the patch it edits, only the bytes that have changed. Ours: a note's tuning and
// bend, each voice by itself; the middle pedal; the low end of its analogue output. 44100 samples a second, as it is. docs/JD-990.md.
#include "vault_jd990.hpp"
#include "vault_jd990_core.hpp"
#include "vault_rom.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <mutex>
namespace amalthea {
namespace {
using jd990::Board; using jd990::u8; using jd990::u32;
constexpr float Loud = 4.5f;
constexpr int Rest = 3700;                              // samples between two changes of what sounds: the system looks every 80 ms, and begins again at each that comes sooner
struct Kit { std::shared_ptr<const jd990::Roms> rom; std::unique_ptr<Board> first; };
std::shared_ptr<const Kit> awake() {
  Jd990Files f; if (!jd990FromFiles(vaultRomFolder("JD990", "JD990_ROM"), f)) return nullptr; auto r = std::make_shared<jd990::Roms>(); r->program = std::move(f.program); for (size_t i = 0; i + 1 < r->program.size(); i += 2) std::swap(r->program[i], r->program[i + 1]);
  // System 1.05 slows every envelope while a control is turned over MIDI: a register is not saved. Mended as in the instruments of those who play it so.
  static constexpr u8 leap[5] = {0x18, 0x7f, 0, 0, 0}, mend[12] = {4, 8, 0x8d, 0x15, 0xf9, 0xf5, 6, 0x15, 4, 0, 0x8d, 0x19}; std::copy(leap, leap + 5, r->program.begin() + 0x5872); std::copy(mend, mend + 12, r->program.begin() + 0x7f00);
  r->wave = jd990::waveOrder(f.wave); auto k = std::make_shared<Kit>(); k->rom = r; k->first = std::make_unique<Board>(r); auto &b = *k->first; jd990::i32 x, y; auto go = [&](int n) { while (n--) b.frame(&x, &y); };
  go(30000); for (int key : {6, 5}) { b.isp.keys[1] |= u8(1 << key); go(8820); b.isp.keys[1] = 0; go(13230); } go(80000);   // an empty memory: F6 and F5 fill it as the factory did
  b.reset(); go(160000); const auto was = b.ep.born; const u8 on[3] = {0x90, 60, 100}, off[3] = {0x90, 60, 0}; b.midi(on, 3); go(3000); if (b.ep.born == was) return nullptr; b.midi(off, 3); go(3000); b.reset(); go(160000); return k;
}
struct Shelf { std::mutex mutex; std::shared_ptr<const Kit> have; std::chrono::steady_clock::time_point last{}; };
Shelf &shelf() { static Shelf s; return s; }
std::shared_ptr<const Kit> kit() {   // read once, shared by every one of them; while it is not there, asked for again every three seconds at most
  auto &[mutex, have, last] = shelf(); std::lock_guard lock(mutex); if (have) return have;
  const auto now = std::chrono::steady_clock::now(); if (last != std::chrono::steady_clock::time_point{} && now - last < std::chrono::seconds(3)) return nullptr; last = now; return have = awake();
}
struct Key { int key = -1, note = 60; float bend = 0; uint32_t age = 0; bool kept = false, up = false; };
constexpr int Blocks[6] = {0, JdCommon, JdCommon + JdToneBytes, JdCommon + 2 * JdToneBytes, JdCommon + 3 * JdToneBytes, JdPatch};

struct Jd990 final : VaultEngine {
  std::shared_ptr<const Kit> k = kit(); std::unique_ptr<Board> b; std::array<float, Jd990Params> v{};
  std::array<Key, 48> key; uint32_t ages = 0; float express = 1, gain = 0, gainTo = 0, every = 0, tempo = 120; int quietFor = 1 << 20, awake = 0; bool held64 = false, held66 = false, gliding = false, moved = true;
  // its patch, on the way to it
  struct Piece { uint16_t at; uint8_t n; }; std::array<Piece, 64> piece; int pieces = 0, next = 0, rest = 0; std::array<u8, JdPatch> want{}, has{}; bool stale = true, blank = true, loading = false;
  struct Blow { u8 note, vel; }; std::array<Blow, 96> later; int laters = 0;
  // whose each voice is: the voices of a note begin together, notes in the order they came, tones in theirs
  struct Sent { u8 note; std::array<int8_t, JdTones> tone; int8_t tones; int age; }; std::array<Sent, 64> sent; int sents = 0, lost = 0; u8 newest = 60;
  struct Whose { u8 note = 60; int8_t tone = -1; }; std::array<Whose, jd990::Channels> whose; std::array<u32, jd990::Channels> born{}; std::array<float, 128> tuned{}, lifted{};
  // the controllers: only those that something listens to, a hundred times a second at most
  enum { CoWheel, CoTouch, CoExpression, CoBreath, CoBend, CoFoot, Controllers }; std::array<int, Controllers> turned{}, told{}; int calm = 0;
  float low[2]{}, still[2]{};
  // what stays once all has fallen: its effects round downwards, and leave a level and a whisper that never end. No tail stands still, so eight seconds of it is an end
  std::array<float, 8> peaks{}; float peak = 0, fade = 1; int second = 0, seconds = 0; bool resting = false;
  void stir() { peak = 0; second = seconds = 0; resting = false; }
  Jd990() { if (k) b = std::make_unique<Board>(*k->first); for (int p = 0; p < Jd990Params; ++p) v[size_t(p)] = vaultJd990().param[p].def; turned[CoBend] = 0x2000; fresh(); }

  int n(int p) const { return jdWhole(p, v[size_t(p)]); }
  int n(int tone, int section, int control) const { return n(jdAt(tone, section, control)); }
  bool solo() const { return n(-1, JsPlay, JpSolo); }
  void level(bool now) { const float x = v[JpVolume]; gainTo = x * x * Loud * std::pow(10.f, float(n(JpTrim)) / 40) * express; if (now) gain = gainTo; }
  void set(int p, float x, bool now) override { if (p < 0 || p >= Jd990Params) return; const int before = n(p); v[size_t(p)] = x; if (p == JpVolume || p == JpTrim) level(now); else if (n(p) != before) stale = moved = true; }

  // ---- the patch it edits
  void compare() {
    stale = false; jdPatch(v.data(), tempo, want.data()); if (gliding) want[0x1a] = 1; pieces = next = 0; int bytes = 0;
    for (int s = 0; s < 5; ++s) for (int i = Blocks[s]; i < Blocks[s + 1];) { if (!blank && want[size_t(i)] == has[size_t(i)]) { ++i; continue; } int end = i + 1; for (int j = end; j < Blocks[s + 1] && j - i < 40 && j - end < 11; ++j) if (blank || want[size_t(j)] != has[size_t(j)]) end = j + 1; piece[size_t(pieces++)] = {uint16_t(i), uint8_t(end - i)}; bytes += end - i; i = end; if (pieces == int(piece.size())) { stale = true; s = 5; break; } }
    loading = blank || bytes > 100; blank = false;
  }
  void pour(int frames) {   // a piece at a time, so that a note never waits for more than one
    if (next < pieces) {
      if (b->waiting()) return; const auto &p = piece[size_t(next)]; const u32 a = (3u << 21) + p.at; u8 q[64] = {0xf0, 0x41, 0x10, 0x57, 0x12, u8(a >> 21 & 127), u8(a >> 14 & 127), u8(a >> 7 & 127), u8(a & 127)}; int c = 9, sum = q[5] + q[6] + q[7] + q[8];
      for (int i = 0; i < p.n; ++i) { const u8 x = want[size_t(p.at + i)] & 127; has[size_t(p.at + i)] = want[size_t(p.at + i)]; q[c++] = x; sum += x; } q[c++] = u8(-sum & 127); q[c++] = 0xf7; b->midi(q, c); if (++next == pieces) rest = Rest; awake = std::max(awake, int(VaultRate)); return;
    }
    if (loading && !b->waiting()) { loading = false; for (int i = 0; i < laters; ++i) blow(later[size_t(i)].note, later[size_t(i)].vel); laters = 0; }
    if (rest > 0) { if (!b->waiting()) rest -= frames; } else if (stale) compare();
  }
  bool busy() const { return stale || next < pieces || rest > 0 || loading; }

  // ---- played
  void blow(int note, int vel) {   // (vel 0: let go)
    const u8 q[3] = {0x90, u8(note), u8(vel)}; b->midi(q, 3); awake = std::max(awake, int(VaultRate)); if (!vel) return; newest = u8(note); Sent s{u8(note), {}, 0, 0};
    for (int t = 0; t < JdTones; ++t) if (n(t, JsWave, JwOn) && !n(t, JsWave, JwDelayMode) && !n(t, JsWave, JwDelay) && note >= n(t, JsKeys, JkLow) && note <= n(t, JsKeys, JkHigh)) { const int by = n(t, JsKeys, JkVelocity), at = n(t, JsKeys, JkPoint), f = n(t, JsKeys, JkFade); if (!by || (by == 1 ? vel <= at + f : vel >= at - f)) s.tone[size_t(s.tones++)] = int8_t(t); }
    if (s.tones && !solo() && sents < int(sent.size())) sent[size_t(sents++)] = s;
  }
  void give(int note, int vel) { if (loading || laters) { if (laters < int(later.size())) later[size_t(laters++)] = {u8(note), u8(vel)}; } else blow(note, vel); }
  void end(Key &e) { const int at = e.note; e.key = -1; e.kept = e.up = false; for (auto &o : key) if (o.key >= 0 && o.note == at) return; give(at, 0); if (solo()) follow(); }
  void follow() { const Key *e = nullptr; for (auto &o : key) if (o.key >= 0 && (!e || o.age > e->age)) e = &o; moved = true; if (e) for (auto &w : whose) w = {u8(e->note), w.tone}; }   // (one voice at a time: it is the newest key's)
  void on(int id, float note, float vel) override {
    if (!b) return; for (auto &o : key) if (o.key == id) end(o);
    Key *e = nullptr; for (auto &o : key) if (o.key < 0) { e = &o; break; } if (!e) { e = &key[0]; for (auto &o : key) if (o.age < e->age) e = &o; end(*e); }
    const int at = std::clamp(int(std::lround(note)), 0, 127); *e = {id, at, every, ++ages, false, false}; tuned[size_t(at)] = note - float(at); lifted[size_t(at)] = every; quietFor = 0; stir(); moved = true; give(at, std::clamp(int(std::lround(vel * 127)), 1, 127)); if (solo()) follow();
  }
  void off(int id, float) override { if (b) for (auto &e : key) if (e.key == id) { if (e.kept) e.up = true; else end(e); } }
  void sustain(bool x) override { if (!b || x == held64) return; held64 = x; const u8 q[3] = {0xb0, 64, u8(x ? 127 : 0)}; b->midi(q, 3); awake = std::max(awake, int(VaultRate)); }
  void sostenuto(bool x) override { if (!b || x == held66) return; held66 = x; for (auto &e : key) if (e.key >= 0) { e.kept = x; if (!x && e.up) end(e); } }   // (ours: it has none)
  void portamento(bool x) override { if (x != gliding) { gliding = x; stale = true; } }
  void touch(int, float p) override { turned[CoTouch] = std::clamp(int(std::lround(p * 127)), 0, 127); }   // (its pressure is every note's)
  void slide(int, float x) override { turned[CoExpression] = turned[CoBreath] = turned[CoFoot] = std::clamp(int(std::lround(x * 127)), 0, 127); }   // (its pedals are up until something is moved)
  void wheel(float x) override { turned[CoWheel] = std::clamp(int(std::lround(x * 127)), 0, 127); }
  void expression(float x) override { express = x; level(false); }   // (VAULT's own is its level: at rest it is full, and so is no pedal of the instrument's)
  void bend(int id, float semis) override { moved = true; for (auto &e : key) if (e.key >= 0 && (id < 0 || e.key == id)) { e.bend = semis; lifted[size_t(e.note)] = semis; } if (id < 0) { every = semis; lifted.fill(semis); turned[CoBend] = std::clamp(0x2000 + int(std::lround(semis / 12 * 8191)), 0, 0x3fff); } }
  void tell(int frames) {
    if ((calm -= frames) > 0 || b->waiting() || loading) return;
    for (int c = 0; c < Controllers; ++c) if (turned[size_t(c)] != told[size_t(c)]) {
      if (n(JpSource1) != Source[c] && n(JpSource2) != Source[c] && n(-1, JsEffectsB, JbSource1) != Source[c] && n(-1, JsEffectsB, JbSource2) != Source[c]) continue;
      const int x = told[size_t(c)] = turned[size_t(c)]; const u8 cc[] = {1, 0, 11, 2, 0, 4}, q[3] = {u8(c == CoTouch ? 0xd0 : c == CoBend ? 0xe0 : 0xb0), u8(c == CoTouch ? x : c == CoBend ? x & 127 : cc[c]), u8(c == CoBend ? x >> 7 : x)}; b->midi(q, c == CoTouch ? 2 : 3); calm = 441; return; }
  }
  static constexpr int Source[Controllers] = {0, 1, 2, 3, 4, 5};
  void letGo() override { if (!b) return; sustain(false); sostenuto(false); for (auto &e : key) if (e.key >= 0) end(e); }
  void quiet() override { if (!b) return; letGo(); for (auto &x : b->ep.voice) x.running = false; for (auto &c : b->csp) { std::fill(c.eram.begin(), c.eram.end(), 0); c.iram.fill(0); } low[0] = low[1] = still[0] = still[1] = 0; quietFor = 1 << 20; }
  void voices(int) override {}                              // (what it costs hardly goes by its voices: the system beneath runs whether they sound or not)
  void fresh() { moved = true; key.fill(Key{}); whose.fill(Whose{}); tuned.fill(0); lifted.fill(every); sents = laters = lost = pieces = next = rest = calm = awake = 0; blank = stale = loading = true; quietFor = 1 << 20; told.fill(0); told[CoBend] = 0x2000; if (b) born = b->ep.born; low[0] = low[1] = still[0] = still[1] = 0; stir(); fade = 1; level(true); }
  void clear() override { express = 1; every = 0; ages = 0; held64 = held66 = gliding = false; turned.fill(0); turned[CoBend] = 0x2000; if (b) *b = *k->first; fresh(); }
  void settle() override { if (!b) return; jd990::i32 l, r; for (int i = 0; i < 60000 && busy(); i += VaultBlock) { pour(VaultBlock); for (int s = 0; s < VaultBlock; ++s) { b->frame(&l, &r); births(); } } awake = 0; quietFor = 1 << 20; }
  void beat(double, float bpm) override { if (std::fabs(bpm - tempo) < .01f) return; tempo = bpm; for (int c : {JbCentre, JbLeft, JbRight}) if (n(-1, JsEffectsB, c) >= 246) stale = true; }

  // ---- whose the voices are that begin
  u32 factor(const Whose &w) const { const float x = tuned[w.note] + (w.tone < 0 || n(w.tone, JsWave, JwBend) ? lifted[w.note] : 0); return x == 0 ? 65536 : u32(std::lround(65536 * std::exp2(double(x) / 12))); }
  void births() {
    auto &e = b->ep; if (e.born == born) return; std::array<int, jd990::Voices> begun; int c = 0; for (int i = 0; i < jd990::Voices; ++i) if (e.born[size_t(i)] != born[size_t(i)]) begun[size_t(c++)] = i; born = e.born; if (!c) return; lost = 0;
    std::sort(begun.begin(), begun.begin() + c, [&](int x, int y) { return e.made[size_t(x)] < e.made[size_t(y)]; }); Sent s{newest, {}, 0, 0}; if (sents) { s = sent[0]; --sents; std::copy(sent.begin() + 1, sent.begin() + 1 + sents, sent.begin()); }
    for (int i = 0; i < c; ++i) { auto &w = whose[size_t(begun[size_t(i)])]; w = {s.note, s.tones == c ? s.tone[size_t(i)] : int8_t(-1)}; e.bend[size_t(begun[size_t(i)])] = factor(w); }
    if (solo()) follow();
  }
  void lean() {
    if (moved) { moved = false; for (int i = 0; i < jd990::Voices; ++i) b->ep.bend[size_t(i)] = factor(whose[size_t(i)]); }
    for (int i = 0; i < sents; ++i) if (!b->waiting() && next >= pieces && (sent[size_t(i)].age += VaultBlock) > 6000) { --sents; std::copy(sent.begin() + i + 1, sent.begin() + 1 + sents, sent.begin() + i); --i; if (++lost >= 4) { wake(); return; } }
  }
  void wake() { const auto t = turned; *b = *k->first; const auto keys = key; fresh(); turned = t; key = keys; for (auto &e : key) if (e.key >= 0) { tuned[size_t(e.note)] = 0; lifted[size_t(e.note)] = e.bend; give(e.note, 80); } if (held64) { held64 = false; sustain(true); } }   // (four notes running have not been answered: it is switched off and on again)
  bool render(float *l, float *r) override {
    if (!b) return false; const bool held = std::any_of(key.begin(), key.end(), [](const Key &e) { return e.key >= 0; }); if (awake > 0) awake -= VaultBlock; if (!held && awake <= 0 && quietFor > int(VaultRate * 8) && !busy() && !b->waiting()) { gain = gainTo; return false; }
    jd990::i32 x, y; pour(VaultBlock); tell(VaultBlock); if (busy() && quietFor > int(VaultRate * .2f)) for (int j = 0; j < 2; ++j) { for (int i = 0; i < VaultBlock; ++i) { b->frame(&x, &y); births(); } pour(VaultBlock); }   // (nothing sounds: a new patch may come sooner)
    lean(); float top = 0; static constexpr float Shelf = .00622f, Coupled = .000285f, Off = 1.f / 44100, On = 1.f / 88;   // its output stage: twice as much under 44 Hz as above 88, as recordings of two instruments have it
    for (int i = 0; i < VaultBlock; ++i) { b->frame(&x, &y); births(); const float in[2] = {float(x) / 8388608.f, float(y) / 8388608.f}; float o[2]; for (int c = 0; c < 2; ++c) { low[c] += Shelf * (in[c] - low[c]); o[c] = in[c] + low[c]; still[c] += Coupled * (o[c] - still[c]); o[c] -= still[c]; }   // (and nothing that stands still: 2 Hz)
      fade = resting ? std::max(0.f, fade - Off) : std::min(1.f, fade + On); peak = std::max({peak, std::fabs(o[0]), std::fabs(o[1])}); gain += (gainTo - gain) * .004f; l[i] = o[0] * gain * fade; r[i] = o[1] * gain * fade; top = std::max({top, std::fabs(in[0]), std::fabs(in[1])}); }
    if (held || held64 || busy()) stir(); else if ((second += VaultBlock) >= int(VaultRate)) { auto &was = peaks[size_t(seconds % 8)]; if (seconds >= 8 && peak < 1e-3f && peak >= .9f * was) resting = true; was = peak; ++seconds; second = 0; peak = 0; }
    if (resting && fade <= 0) quietFor = 1 << 20; else if (top > 3e-5f) quietFor = 0; else if (quietFor < 1 << 20) quietFor += VaultBlock; return true;
  }
  void view(VaultState::View &q) const override {
    q.voice.fill(0); q.note.fill(-1); if (!b) return; int c = 0;
    for (int i = 0; i < jd990::Voices && c < int(q.voice.size()); ++i) if (b->ep.voice[size_t(i)].running) { const float x = float(std::abs(b->tvf.voice[size_t(i)].amplitude.value)) / float(1 << 28); if (x < .004f) continue; const int note = whose[size_t(i)].note; int at = 0; while (at < c && q.note[size_t(at)] != note) ++at; if (at == c) q.note[size_t(c++)] = int8_t(note); q.voice[size_t(at)] = std::max(q.voice[size_t(at)], std::clamp(std::sqrt(x), .05f, 1.f)); }
  }
};
} // namespace
void jd990Rest() { auto &s = shelf(); std::lock_guard lock(s.mutex); s.have.reset(); s.last = {}; }
bool jd990There() { static bool there = false; if (!there) there = kit() != nullptr; return there; }
bool jd990Shape(int wave, std::array<float, JdShape> &o) {   // for a key in the middle; the wave ROM's own tables say where it lies
  o.fill(0); if (wave < 0 || wave >= JdWaves || !jd990There()) return false; const auto k = kit(); const auto &w = k->rom->wave; auto at = [&](u32 a) { return u32(a < w.size() ? w[a] : 0); }; const u32 r = 0x5fd24c + 60 * u32(wave); int z = 0; while (z < 15 && at(r + 12 + u32(z)) < 60) ++z;
  const u32 s = 0x5f853c + 18 * (at(r + 28 + 2 * u32(z)) << 8 | at(r + 29 + 2 * u32(z))); auto three = [&](u32 a) { return at(a) << 16 | at(a + 1) << 8 | at(a + 2); }; const u32 start = three(s + 1), loop = three(s + 4), end = three(s + 7); if (!(start < end && end < w.size() && loop <= end)) return false;
  std::vector<float> x; float p = 0; for (u32 a = start; a <= end && x.size() < 60000; ++a) { const u32 e = w[(a & 0xf00000) | (a & 0xfffff) >> 5]; const int c = a & 16 ? int(e >> 4) : int(e & 15); p += c > 10 ? 0 : std::ldexp(float(int8_t(w[a])), c); x.push_back(p); }
  const size_t from = std::min<size_t>(loop - start, x.size() - 1), left = x.size() - from; size_t turn = 0; float best = 0; const size_t span = std::min<size_t>(left / 2, 1200); const auto within = [&](size_t i) { return x[from + i]; };
  if (span > 24) { std::vector<float> like(span); for (size_t d = 12; d < span; ++d) { double a = 0, m = 0, t = 0; for (size_t i = 0; i < span; ++i) { a += within(i) * within(i + d); m += within(i) * within(i); t += within(i + d) * within(i + d); } like[d] = float(a / std::sqrt(m * t + 1)); } size_t d = 12; while (d < span && like[d] > .5f) ++d; for (; d < span; ++d) best = std::max(best, like[d]); d = 12; while (d < span && like[d] > .5f) ++d; for (; d + 1 < span && !turn; ++d) if (like[d] > .9f * best && like[d] >= like[d + 1]) turn = d; }
  const bool turns = turn && best > .7f; const size_t first = turns ? from : 0, much = turns ? 2 * turn : std::min<size_t>(x.size() - 1, 4000); float mean = 0, most = 1; for (int i = 0; i < JdShape; ++i) { o[size_t(i)] = x[std::min(first + much * size_t(i) / JdShape, x.size() - 1)]; mean += o[size_t(i)] / JdShape; } for (auto &q : o) { q -= mean; most = std::max(most, std::fabs(q)); } for (auto &q : o) q /= most; return true;
}
std::unique_ptr<VaultEngine> vaultJd990Engine() { return std::make_unique<Jd990>(); }
} // namespace amalthea
