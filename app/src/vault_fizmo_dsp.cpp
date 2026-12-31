// SPDX-License-Identifier: GPL-3.0-or-later
// Fizmo's sound: the instrument's own operating system on an interpreter (vault_fizmo_core.*), played as it is from outside. Notes, pedals,
// wheel and pressure are given to it as MIDI, the five knobs as its front panel sends them; an oscillator's controls are written where its
// program keeps the sound it edits, which is what its own editing does; its effects are asked for by NRPN and mixed with its MIX knob.
// Ours: a note's tuning and bend, each voice by itself, and how a voice goes when there are too many. 44100 samples a second, as it is.
#include "vault_fizmo.hpp"
#include "vault_fizmo_core.hpp"
#include "vault_rom.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <mutex>
namespace amalthea {
namespace {
using fizmo::Machine; using fizmo::u8; using fizmo::u16; using fizmo::u32;
// ---- where things stand in its memory
constexpr u32 SoundAt = 0x2a380, SoundSize = 0x1f4, SecondOsc = 0xb4, PresetAt = 0xda20, EffectMoved = 0x40, BlockAt = 0x5c, BlockEnd = 0x14a, OwnMix = 0x88, VariationMix = 0x124, RoomMix = 0xa4, BendUp = 0x39, BendDown = 0x3a, SoundBus = 0x3d;
constexpr u32 FirstPresets = 0x27958, LastPresets = 0x3bc08, PresetSize = 0x200, WaveSums = 0x19d48, WaveFirst = 0x19dd8, WaveZones = 0x18f78; constexpr int WaveGroups = 72;
constexpr u32 place(int i) { return u32(i <= 22 ? i + 0x95 : i <= 50 ? i + 0xa5 : i <= 51 ? i + 0xa6 : i <= 74 ? i + 0xa7 : i <= 77 ? i + 0xa6 : i <= 93 ? i + 0xaa : i <= 109 ? i + 0xae : i <= 125 ? i + 0xb2 : i + 0xb6); }
constexpr u32 WaveBank = 0xd8, WaveSum = 0xda;            // two bytes each, in an oscillator's record
constexpr int bankOf(int w) { return w < 2 ? 0x43 + w : w < 3 ? 0x6e : w < 11 ? 0x14a : w < 20 ? 0x14b : w < 27 ? 0x14c : w < 41 ? 0x14d : w < 42 ? 0x14e : w < 44 ? 0x166 : w < 47 ? 0x168 : 0x16a; }
constexpr int KnobAt[5] = {9, 13, 6, 5, 3}, MixKnob = 15, InsertButton = 4, RoomButton = 1;   // F, I, Z, M, O as its panel numbers them
constexpr float Loud = 5.2f;

struct Kit { std::shared_ptr<const fizmo::Rom> rom; std::unique_ptr<Machine> first; int group[FzWaves] = {}; u16 sum[FzWaves] = {}; };   // (first: switched on, and ready to be copied)
u16 word(const std::vector<u8> &b, u32 a) { return u16(b[a] << 8 | b[a + 1]); }
u32 wide(const std::vector<u8> &b, u32 a) { return u32(word(b, a)) << 16 | word(b, a + 2); }
void tell(Machine &m, int i, int x) { x &= 0x3fff; const u8 q[12] = {0xb0, 0x63, 1, 0xb0, 0x62, u8(i), 0xb0, 6, u8(x >> 7), 0xb0, 0x26, u8(x & 127)}; m.midi(q, 12); }
std::shared_ptr<const Kit> awake() {
  FizmoFiles f; if (!fizmoFromFiles(vaultRomFolder("FIZMO", "FIZMO_ROM"), f)) return nullptr; auto r = std::make_shared<fizmo::Rom>(); if (!fizmo::fizmoImage(f.system, r->flash)) return nullptr;
  r->wave.resize(fizmo::WaveWords); for (size_t i = 0; i < fizmo::WaveWords; ++i) r->wave[i] = fizmo::i16(u16(f.wave[2 * i] << 8 | f.wave[2 * i + 1]));
  auto k = std::make_shared<Kit>(); k->rom = r; int n = 0; for (int g = 0; g < WaveGroups; ++g) if (const u16 s = word(r->flash, WaveSums + u32(2 * g))) { if (n < FzWaves) { k->group[n] = g; k->sum[n] = s; } ++n; } if (n != FzWaves) return nullptr;
  k->first = std::make_unique<Machine>(r); auto &m = *k->first; if (!m.boot()) return nullptr; { const u8 first[2] = {0xc0, 0}; m.midi(first, 2); m.run(40000); for (int k = 0; k < 5; ++k) m.turn(KnobAt[k], 40); m.run(2000); for (int k = 0; k < 5; ++k) m.turn(KnobAt[k], (k == 1 || k == 2 ? 64 : 0) * 8 + 4); m.run(2000); }   // (I and Z in the middle, F, M and O at nothing)
  for (int s = 0; s < 4; ++s) { tell(m, 2 + 7 * s, 0); tell(m, 3 + 7 * s, 127); tell(m, 4 + 7 * s, 3); }   // every sound on the whole keyboard with both its oscillators: which of them sound is an oscillator's own
  m.run(12000); for (u32 s = 0; s < 4; ++s) m.ram[SoundAt + SoundSize * s + BendUp] = m.ram[SoundAt + SoundSize * s + BendDown] = 0, m.ram[SoundAt + SoundSize * s + SoundBus] = 0xff;   // (.. and where a sound goes is its oscillators' own)
    // (a bend is ours, voice by voice; the wheel stays a source of its own)
  for (u32 o = 0; o < FzOscs; ++o) m.ram[SoundAt + SoundSize * (o / 2) + SecondOsc * (o & 1) + place(1)] = 0; return k;
}
struct Shelf { std::mutex mutex; std::shared_ptr<const Kit> have; std::chrono::steady_clock::time_point last{}; };
Shelf &shelf() { static Shelf s; return s; }
std::shared_ptr<const Kit> kit() {   // read once, shared by every one of them; while it is not there, asked for again every three seconds at most
  auto &[mutex, have, last] = shelf(); std::lock_guard lock(mutex); if (have) return have;
  const auto now = std::chrono::steady_clock::now(); if (last != std::chrono::steady_clock::time_point{} && now - last < std::chrono::seconds(3)) return nullptr; last = now; return have = awake();
}
struct Key { int key = -1, note = 60; float cents = 0, bend = 0; uint32_t age = 0; };

struct Fizmo final : VaultEngine {
  std::shared_ptr<const Kit> k = kit(); std::unique_ptr<Machine> m; std::array<float, FizmoParams> v{};
  std::array<Key, 48> key; uint32_t ages = 0; float express = 1, gain = 0, gainTo = 0, every = 0; int quietFor = 1 << 20, awake = 0, wheeled = 0, pressed = 0, bentTo = 0x2000, most = fizmo::Voices, tempo = 0;
  std::array<bool, fizmo::Voices> dying{}; std::array<u32, fizmo::Voices> born{};
  static constexpr int Lapse = 64; std::array<float, fizmo::Voices> loose{}, lasts{}; std::array<u32, fizmo::Voices> seen{}; int lapse = 0; bool held64 = false, held66 = false;
  // its effects, one thing after another
  int hasFx = -1, hasSet = -1, hasRoom = -1, bound = 0, turned = -1, tries = 0, stirred = 4, pause = 0, loading = 0, phase = 0;
  Fizmo() { if (k) m = std::make_unique<Machine>(*k->first); for (int p = 0; p < FizmoParams; ++p) v[size_t(p)] = vaultFizmo().param[p].def; fresh(); }

  // ---- the panel to its memory
  int n(int p) const { return fzWhole(p, v[size_t(p)]); }
  u8 *record(int o) { return &m->ram[SoundAt + SoundSize * u32(o / 2) + SecondOsc * u32(o & 1)]; }
  void oscillator(int o, int p) {
    u8 *r = record(o); const int i = fzNumber(p), x = n(p); switch (i) {
      case 51: r[WaveBank] = u8(bankOf(x) >> 8); r[WaveBank + 1] = u8(bankOf(x)); r[WaveSum] = u8(k->sum[x]); r[WaveSum + 1] = u8(k->sum[x] >> 8); break;
      case 74: case 75: { const u8 bit = u8(1 << (i - 74)); u8 &b = r[place(74)]; b = u8(x ? b | bit : b & ~bit); if (i == 74) m->stiff[o] = !x; break; }
      default: r[place(i)] = u8(x);
    }
  }
  void knob(int p) { m->turn(KnobAt[p - ZpF], (n(p) + (p == ZpI || p == ZpZ ? 64 : 0)) * 8 + 4); }
  void clockTo(float bpm) { const int t = std::clamp(int(std::lround(bpm * 16)), 25 * 16, 320 * 16); if (!m || t == tempo) return; tempo = t; const double b = t / 16.; const u16 inc = u16(b * 69.9051), rate = u16(b * 104.8576), whole = u16(std::lround(b)); auto put = [&](u32 a, u16 x) { m->ram[a] = u8(x >> 8); m->ram[a + 1] = u8(x); }; put(0x72dc, inc); put(0x72e2, inc); put(0x72e4, rate); put(0x1870, whole); put(0x940a, whole); }
  void level(bool now) { gainTo = v[ZpVolume] * v[ZpVolume] * Loud * std::pow(10.f, float(n(ZpLevel)) / 40) * express; if (now) gain = gainTo; }
  void give(int p) {
    if (!m) return; if (p >= FzPlayControls) { oscillator((p - FzPlayControls) / FzOscControls, p); return; }
    switch (p) { case ZpVolume: case ZpLevel: level(false); break; case ZpF: case ZpI: case ZpZ: case ZpM: case ZpO: knob(p); break; case ZpClock: case ZpTempo: if (n(ZpClock)) clockTo(float(n(ZpTempo))); break; default: tries = 0; break; }
  }
  void whole() { if (!m) return; for (int p = 0; p < FizmoParams; ++p) if (p < ZpF || p > ZpO || n(p)) give(p); level(true); if (!n(ZpClock)) clockTo(120); }
  void set(int p, float x, bool now) override { if (p < 0 || p >= FizmoParams) return; const int was = n(p); v[size_t(p)] = x; if (p == ZpVolume || n(p) != was) give(p); if (now && (p == ZpVolume || p == ZpLevel)) gain = gainTo; }

  // ---- its effects. Loading and fading into it take it a second and a third (its mix knob is not heard before), and it goes on playing. Where its mixes stand is read back from its memory.
  bool own() const { return fzSettingPreset(n(ZpEffect), n(ZpSetting)) >= 0; }
  int stands(bool room) const { const u32 a = PresetAt + (room ? RoomMix : own() ? OwnMix : VariationMix); return m->ram[a] << 8 | m->ram[a + 1]; }
  void load() {
    const int e = n(ZpEffect), from = fzSettingPreset(e, n(ZpSetting)), p = std::max(from, 0); const auto &f = k->rom->flash; const u32 at = p < 32 ? FirstPresets + PresetSize * u32(p) : LastPresets + PresetSize * u32(p - 32); u8 *q = &m->ram[PresetAt];
    std::copy(f.begin() + at + EffectMoved, f.begin() + at + EffectMoved + 2, q + EffectMoved);   // (what moves the effect: one of the sources the oscillators have)
    std::copy(f.begin() + at + BlockAt, f.begin() + at + BlockEnd, q + BlockAt); q[OwnMix] = q[VariationMix] = q[RoomMix] = 0; q[OwnMix + 1] = q[VariationMix + 1] = u8(n(ZpMix)); q[RoomMix + 1] = u8(n(ZpReverbMix));
    const int code = fzEffect(e).code; tell(*m, 30, code >> 8); tell(*m, 31, code & 255); tell(*m, 32, from < 0 ? std::min(n(ZpSetting), int(fzEffect(e).variations)) : 0x3fff); tell(*m, 33, n(ZpReverb)); hasFx = e; hasSet = std::min(n(ZpSetting), fzSettings(e) - 1); hasRoom = n(ZpReverb); loading = pause = 60000; tries = phase = stirred = 0; turned = -1;
  }
  bool busy() const { return pause > 0 || stirred < 4 || hasFx != n(ZpEffect) || hasSet != std::min(n(ZpSetting), fzSettings(n(ZpEffect)) - 1) || hasRoom != n(ZpReverb) || (tries < 5 && (stands(false) != n(ZpMix) || stands(true) != n(ZpReverbMix))); }
  void effects(int frames) {
    if (loading > 0) loading -= frames; if (pause > 0) { pause -= frames; if (pause > 0) return; } if (m->waiting()) { pause = 64; return; }
    if (phase) { m->press(phase, false); phase = 0; pause = 4000; return; }   // (a button is held a hundredth of a second)
    if (hasFx != n(ZpEffect) || hasSet != std::min(n(ZpSetting), fzSettings(n(ZpEffect)) - 1)) { load(); return; }
    if (hasRoom != n(ZpReverb)) { hasRoom = n(ZpReverb); tell(*m, 33, hasRoom); loading = pause = 12000; return; }
    while (stirred < 4) { const int p = stirred < 2 ? int(ZpF) : int(ZpO); if (own() || !n(p)) { stirred += 2; continue; } m->turn(KnobAt[p - ZpF], (stirred & 1 ? n(p) : n(p) ^ 4) * 8 + 4); ++stirred; pause = 900; return; }   // (one of its own variations starts where the knobs stand; the settings of a preset follow a knob only once it is moved)
    if (tries >= 5) return;
    for (bool room : {false, true}) if (const int to = n(room ? ZpReverbMix : ZpMix); stands(room) != to) {
      const int b = room ? RoomButton : InsertButton; if (bound != b) { bound = b; phase = b; turned = -1; m->press(b, true); pause = 400; return; }
      if (turned == to) { ++tries; m->turn(MixKnob, (to ^ 64) * 8 + 4); turned = -1; pause = 1500; if (tries == 3) bound = 0; return; }   // (it had not been heard: away and back again)
      m->turn(MixKnob, to * 8 + 4); turned = to; pause = 700; return;
    }
  }

  // ---- played
  void send(std::initializer_list<int> b) { u8 q[4]; int c = 0; for (int x : b) q[c++] = u8(x); m->midi(q, c); awake = std::max(awake, int(VaultRate)); }
  void lift(const Key &e) { m->tuned[size_t(e.note)] = std::exp2(e.cents / 12); m->lifted[size_t(e.note)] = std::exp2(e.bend / 12); }
  void end(Key &e) { const int at = e.note; e.key = -1; for (auto &o : key) if (o.key >= 0 && o.note == at) return; send({0x80, at, 64}); }
  void on(int id, float note, float vel) override {
    if (!m) return; for (auto &o : key) if (o.key == id) end(o);
    Key *e = nullptr; for (auto &o : key) if (o.key < 0) { e = &o; break; } if (!e) { e = &key[0]; for (auto &o : key) if (o.age < e->age) e = &o; end(*e); }
    e->key = id; e->note = std::clamp(int(std::lround(note)), 0, 127); e->cents = note - float(e->note); e->bend = every; e->age = ++ages; lift(*e); quietFor = 0; send({0x90, e->note, std::clamp(int(std::lround(vel * 127)), 1, 127)});
  }
  void off(int id, float) override { if (m) for (auto &e : key) if (e.key == id) end(e); }
  void pedal(int cc, bool b) { if (!m) return; (cc == 64 ? held64 : held66) = b; send({0xb0, cc, b ? 127 : 0}); }
  void sustain(bool b) override { pedal(64, b); }
  void sostenuto(bool b) override { pedal(66, b); }
  void portamento(bool) override {}                         // (its glide is the oscillator's own)
  void touch(int, float p) override { const int x = std::clamp(int(std::lround(p * 127)), 0, 127); if (m && x != pressed) { pressed = x; send({0xd0, x}); } }   // (its pressure is every note's)
  void bend(int id, float semis) override {
    if (!m) return; for (auto &e : key) if (e.key >= 0 && (id < 0 || e.key == id)) { e.bend = semis; lift(e); }
    if (id < 0) { every = semis; for (auto &x : m->lifted) x = std::exp2(semis / 12); const int w = std::clamp(0x2000 + int(std::lround(semis / 12 * 8191)), 0, 0x3fff); if (w != bentTo) { bentTo = w; send({0xe0, w & 127, w >> 7}); } }
  }
  void wheel(float x) override { const int w = std::clamp(int(std::lround(x * 127)), 0, 127); if (m && w != wheeled) { wheeled = w; send({0xb0, 1, w}); } }
  void expression(float x) override { express = x; level(false); }
  void letGo() override { if (!m) return; pedal(64, false); pedal(66, false); for (auto &e : key) if (e.key >= 0) end(e); }
  void quiet() override { if (!m) return; letGo(); for (int i = 0; i < fizmo::Voices; ++i) m->otto.end(i); m->esp.dram.fill(0); for (auto &e : key) e.key = -1; quietFor = 1 << 20; }
  void voices(int x) override { most = std::clamp(x * 4, 16, fizmo::Voices); }
  void fresh() { key.fill(Key{}); dying.fill(false); if (m) for (int i = 0; i < fizmo::Voices; ++i) born[size_t(i)] = m->born[i]; hasFx = hasSet = hasRoom = turned = -1; bound = tries = pause = loading = phase = tempo = awake = 0; quietFor = 1 << 20; wheeled = pressed = 0; bentTo = 0x2000; whole(); }
  void clear() override { express = 1; every = 0; ages = 0; held64 = held66 = false; loose.fill(0); lapse = 0; if (m) *m = *k->first; fresh(); }
  void settle() override { if (!m) return; for (int i = 0; i < 160000 && (busy() || i < 256); i += 64) { effects(64); m->run(64); } m->run(8000); awake = 0; quietFor = 1 << 20; }

  // A control turned under a held note can make the system miss that it is let go. A voice whose key and pedals are up for longer than all the stages of its envelope take is ended: no sound of its own lasts that long.
  void forgotten() {
    float longest = 0; for (int o = 0; o < FzOscs; ++o) if (fzOn(v.data(), o)) { float t = 0; for (int stage : {ZeT1, ZeT2, ZeT3, ZeT4, ZeRelease}) t += fzSeconds(n(fzAt(o, ZsAmpEnv, stage))); longest = std::max(longest, t); }
    for (int i = 0; i < fizmo::Voices; ++i) { const size_t at = size_t(i); if (seen[at] != m->born[i]) { seen[at] = m->born[i]; loose[at] = lasts[at] = 0; } lasts[at] = std::max(lasts[at], longest); bool down = held64 || held66 || !m->otto.a.run[i]; const int note = m->key(i); for (auto &e : key) down |= e.key >= 0 && e.note == note; loose[at] = down ? 0 : loose[at] + Lapse * VaultBlock / float(VaultRate); if (loose[at] > lasts[at] * 1.5f + 2) dying[at] = true; }
  }
  // Every voice: tuned as its key is; when there are more than there is room for, the softest go, those of keys let go first, and are heard going.
  void lean() {
    if (++lapse >= Lapse) { lapse = 0; forgotten(); }
    int live = 0; for (int i = 0; i < fizmo::Voices; ++i) {
      const size_t at = size_t(i); if (born[at] != m->born[i]) { born[at] = m->born[i]; dying[at] = false; } if (!m->otto.a.run[i]) { dying[at] = false; continue; }
      m->otto.bend(i, m->factor(i)); if (dying[at]) { float &x = m->otto.louder[i]; x *= .88f; if (x < .002f) { m->otto.end(i); dying[at] = false; } } else ++live;
    }
    for (int spare = std::min(live - most, 8); spare > 0; --spare) { int at = -1; float least = 1e18f; for (int i = 0; i < fizmo::Voices; ++i) if (m->otto.a.run[i] && !dying[size_t(i)]) { bool down = false; const int note = m->key(i); for (auto &e : key) down |= e.key >= 0 && e.note == note; const float x = strength(i) + (down ? 1e6f : 0); if (x < least) { least = x; at = i; } } if (at < 0) break; dying[size_t(at)] = true; }
  }
  float strength(int i) const { return float(std::max(m->otto.a.level[fizmo::Otto::Lvol][i], m->otto.a.level[fizmo::Otto::Rvol][i])) / float(0x10000 << fizmo::Otto::RampFrac); }
  void beat(double, float bpm) override { if (!n(ZpClock)) clockTo(bpm); }
  bool render(float *l, float *r) override {
    if (!m) return false; const bool held = std::any_of(key.begin(), key.end(), [](const Key &e) { return e.key >= 0; }); if (awake > 0) awake -= VaultBlock; if (!held && awake <= 0 && quietFor > int(VaultRate * 6) && !busy() && !m->waiting()) { gain = gainTo; return false; }
    effects(VaultBlock); if (loading > 0 && !held && quietFor > int(VaultRate * .2f)) for (int i = 0; i < 2; ++i) { m->run(64); effects(64); }   // (nothing sounds: a new effect may come sooner)
    lean(); float o[VaultBlock][2] = {}, top = 0; m->render(o, VaultBlock); for (int i = 0; i < VaultBlock; ++i) { gain += (gainTo - gain) * .004f; l[i] = o[i][0] * gain; r[i] = o[i][1] * gain; top = std::max({top, std::fabs(o[i][0]), std::fabs(o[i][1])}); }
    if (top > 3e-5f) quietFor = 0; else if (quietFor < 1 << 20) quietFor += VaultBlock; return true;
  }
  void view(VaultState::View &q) const override { q.voice.fill(0); q.note.fill(-1); if (!m) return; int c = 0; for (int i = 0; i < fizmo::Voices && c < int(q.voice.size()); ++i) if (m->otto.a.run[i]) { const float x = strength(i) * m->otto.louder[i]; if (x < .02f) continue; const int note = m->key(i) & 127; int at = 0; while (at < c && q.note[size_t(at)] != note) ++at; if (at == c) { q.note[size_t(c++)] = int8_t(note); } q.voice[size_t(at)] = std::max(q.voice[size_t(at)], std::clamp(x * x * 1.2f, .05f, 1.f)); } }
};
} // namespace
void fizmoRest() { auto &s = shelf(); std::lock_guard lock(s.mutex); s.have.reset(); s.last = {}; }
bool fizmoThere() { static bool there = false; if (!there) there = kit() != nullptr; return there; }
bool fizmoShape(int wave, float at, std::array<float, FzShape> &o) {   // one turn of a wave, `at` of the way through it, for a key in the middle; the screen's
  o.fill(0); if (wave < 0 || wave >= FzWaves || !fizmoThere()) return false; const auto k = kit(); const auto &f = k->rom->flash; u32 z = word(f, WaveFirst + u32(2 * k->group[wave])); while (f[WaveZones + 16 * z] < 48 && f[WaveZones + 16 * z] < 127) ++z;
  const u32 r = WaveZones + 16 * z, start = wide(f, r + 4) >> 4, loop = wide(f, r + 8) >> 4, end = wide(f, r + 12) >> 4; if (!(start < end && loop < end && end < fizmo::WaveWords)) return false;
  const u32 turn = std::clamp<u32>(end - loop, 16, 2048), from = start + u32(std::clamp(at, 0.f, 1.f) * float(end - start > turn ? end - start - turn : 0)) / turn * turn; float most = 1; for (int i = 0; i < FzShape; ++i) { const float x = k->rom->wave[std::min(from + turn * u32(i) / FzShape, fizmo::WaveWords - 1)]; o[size_t(i)] = x; most = std::max(most, std::fabs(x)); } for (auto &x : o) x /= most; return true;
}
std::unique_ptr<VaultEngine> vaultFizmoEngine() { return std::make_unique<Fizmo>(); }
} // namespace amalthea
