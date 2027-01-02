// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA played from a keyboard (docs/LUNA.md): one key at a time touches the pads and gives the note. The machine runs while a key is down.
// When the last is up its clocks may go on for a moment (AFTER); then every gate closes and what was open rings out.
#include "vault_luna.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
constexpr float BlockTime = float(VaultBlock) / VaultRate;
struct Luna final : VaultEngine {
  struct Key { int key = -1; float note = 60, velocity = 0, pressure = 0; bool down = false, held = false, sost = false; uint32_t age = 0; int pad = -1; bool lives() const { return down || held; } };
  LunaCore core{VaultRate}; LunaSettings s; std::vector<float> v = std::vector<float>(size_t(LunaParams));
  std::array<Key, 16> key{}; uint32_t ages = 0; bool sus = false, awake = false, dirty = true, now = true, shut = false;
  float wheeled = 0, press = 0, express = 1, strength = 1, level = 0, tail = 1, sleepy = 0, tempo = 120, left = 0; int turn = -1, sounding = -1;
  std::array<int, 3> wait{}; std::array<bool, 3> pads{}; int noteWait = 0;
  Luna() { const auto &m = vaultLuna(); for (int k = 0; k < LunaParams; ++k) v[size_t(k)] = m.param[k].def; }

  void set(int k, float x, bool at) override { if (k < 0 || k >= LunaParams) return; v[size_t(k)] = x; dirty = true; now |= at; }
  // ---- the keys
  const Key *newest() const { const Key *a = nullptr; for (const auto &e : key) if (e.lives() && (!a || e.age > a->age)) a = &e; return a; }
  void touchPad(int k, bool down) {   // a pad already touched is let go for a moment, so that it is heard to be touched again
    const size_t i = size_t(k); if (!down) { wait[i] = 0; if (pads[i]) core.pad(k, false); pads[i] = false; return; } if (pads[i]) { core.pad(k, false); wait[i] = 3; } else core.pad(k, true); pads[i] = true;
  }
  void on(int k, float n, float vel) override {
    if (!awake) { shut = false; now = true; hand(); core.clear(); awake = true; level = 0; turn = -1; } tail = 1; sleepy = 0; left = 0; if (shut) { shut = false; dirty = true; }
    Key *q = nullptr; for (auto &e : key) if (e.key == k) q = &e; if (!q) for (auto &e : key) if (!e.lives()) { q = &e; break; } if (!q) { q = &key[0]; for (auto &e : key) if (e.age < q->age) q = &e; } *q = Key{k, n, vel, 0, true, false, false, ++ages}; strength = vel;
    const int how = lnPlaceOf(v.data(), LnKeys), note = int(std::lround(n)); if (how == LkTurn) turn = (turn + 1) % 3; const int which = how == LkTurn ? turn : ((note % 3) + 3) % 3; q->pad = how == LkAll ? -1 : which; for (int p = 0; p < 3; ++p) { if (how == LkAll || p == which) touchPad(p, true); else if (pads[size_t(p)]) touchPad(p, false); }
    if (sounding >= 0) { core.note(sounding, false); noteWait = 3; } else core.note(note, true); sounding = note; lean();
  }
  void lean() { const Key *a = newest(); press = a ? a->pressure : 0; dirty = true; }
  void gone() {   // a key fewer: the one before it takes the note again, or nobody plays
    const Key *a = newest(); if (a) { const int n = int(std::lround(a->note)); if (n != sounding) { if (!noteWait) { core.note(sounding, false); core.note(n, true); } sounding = n; } if (a->pad >= 0) for (int p = 0; p < 3; ++p) if (pads[size_t(p)] != (p == a->pad)) touchPad(p, p == a->pad); lean(); return; }
    for (int p = 0; p < 3; ++p) touchPad(p, false); if (sounding >= 0) core.note(sounding, false); noteWait = 0; sounding = -1; left = lunaAfter(lnPlaceOf(v.data(), LnAfter)) * 15 / tempo; if (left <= 0) { shut = true; dirty = true; }
  }
  void off(int k, float) override { bool any = false; for (auto &e : key) if (e.key == k && e.down) { e.down = false; if (sus || e.sost) e.held = true; else { e = Key{}; any = true; } } if (any) gone(); }
  void sustain(bool b) override { sus = b; if (b) return; bool any = false; for (auto &e : key) if (e.held && !e.sost) { e = Key{}; any = true; } if (any) gone(); }
  void sostenuto(bool b) override { bool any = false; for (auto &e : key) { const bool had = e.sost; e.sost = b && (e.down || had); if (!b && had && e.held && !sus) { e = Key{}; any = true; } } if (any) gone(); }
  void portamento(bool) override {}
  void touch(int k, float p) override { for (auto &e : key) if (k < 0 || e.key == k) e.pressure = p; lean(); }
  void bend(int, float) override {}   // (its oscillators go by the notes of a scale: there is nothing between them)
  void wheel(float x) override { wheeled = x; dirty = true; }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; bool any = false; for (auto &e : key) { any |= e.lives(); e = Key{}; } if (any) gone(); }
  void quiet() override { for (auto &e : key) e = Key{}; sus = false; sounding = -1; pads = {}; wait = {}; noteWait = 0; left = 0; shut = false; if (awake) core.clear(); awake = false; level = 0; dirty = true; }
  void clear() override { quiet(); core.clear(); wheeled = press = 0; express = strength = 1; ages = 0; turn = -1; tempo = 120; now = dirty = true; }
  void beat(double sixteenth, float bpm) override { tempo = std::clamp(bpm, 20.f, 400.f); core.beat(sixteenth, bpm); }

  void hand() {   // the panel, the wheel on CTL1 and the touch on CTL2 of slot A, and every gate closed once nobody plays
    s = lunaSettings(v.data()); s.ctl[0][0] = int16_t(std::min(LunaKnob, int(s.ctl[0][0]) + int(wheeled * LunaKnob))); s.ctl[0][1] = int16_t(std::min(LunaKnob, int(s.ctl[0][1]) + int(press * LunaKnob)));
    if (shut) { s.lpgFrom.fill(LgNone); for (int k = 0; k < 3; ++k) s.from[size_t(LiLpg1 + k)] = -1; } core.set(s, now); now = dirty = false;
  }
  bool render(float *l, float *r) override {
    if (!awake) { dirty = true; return false; } if (dirty) hand();
    for (int p = 0; p < 3; ++p) if (wait[size_t(p)] && !--wait[size_t(p)]) core.pad(p, true); if (noteWait && !--noteWait && sounding >= 0) core.note(sounding, true);
    core.render(l, r, VaultBlock); if (left > 0 && (left -= BlockTime) <= 0) { shut = true; dirty = true; }
    const float velo = v[LnVelocity], to = v[LnVolume] * v[LnVolume] * 2.8f * express * (1 - velo * (1 - strength));
    if (shut) { sleepy += BlockTime; if (sleepy > 6) tail *= std::exp(-BlockTime / .8f); if ((core.quiet() && sleepy > .3f) || tail < 1e-4f) { core.clear(); awake = false; level = 0; dirty = true; return false; } }   // (an echo that feeds itself is not let go on for ever)
    if (level <= 0) level = to * tail; const float by = (to * tail - level) / (VaultBlock * 6); for (int i = 0; i < VaultBlock; ++i) { level += by; l[i] *= level; r[i] *= level; } return true;
  }
  // voice: the three gates; form: every output's lamp, 0 .. 100, then where each sequence stands, from 1
  void view(VaultState::View &w) const override {
    w.voice.fill(0); w.note.fill(-1); w.form.fill(0); if (!awake) return; for (int k = 0; k < 3; ++k) { w.voice[size_t(k)] = std::clamp(core.gate(k), 0.f, 1.f); w.note[size_t(k)] = int8_t(std::clamp(sounding, -1, 127)); }
    for (int o = 0; o < LunaOuts; ++o) w.form[size_t(o)] = int8_t(std::clamp(int(core.lamp(o) * 100), 0, 100)); for (int q = 0; q < 2; ++q) w.form[size_t(LunaOuts + q)] = int8_t(core.step(q) + 1);
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultLunaEngine() { return std::make_unique<Luna>(); }
} // namespace amalthea
