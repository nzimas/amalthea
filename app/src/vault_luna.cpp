// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA's panel as a table, where everything stands, what is heard of it, how its recipes are written, its draws (docs/LUNA.md).
#include "vault_luna.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <sstream>
namespace amalthea {
namespace {
constexpr uint32_t Gold = 0xe2b64e, White = 0xeceae4;
constexpr float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
const char *const wDiv[] = {"LOW", "MIDDLE", "HIGH"}, *const wTrig[] = {"SUSTAIN", "TRIGGER"}, *const wFx[] = {"NONE", "DRIVE", "DELAY", "RVERB", "TLLPF", "TLBPF", "TLHPF", "SVLPF", "SVBPF", "SVHPF", "COMB", "CRUSH", "CHORS", "PHASR"};
const char *const wScale[] = {"EDO12", "MAJ", "MIN", "MAJ5", "MIN5", "EDO7", "EDO9", "EDO15", "EDO17", "NONE"}, *const wRoot[] = {"A", "A#", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#"}, *const wLpg[] = {"PAD", "DRONE", "SEQ1", "SEQ2", "CLOCK", "NOTE", "NONE"}, *const wPad[] = {"TOUCH", "CLOCK", "NOTE"};
const char *const wPitch[] = {"KNOB", "SEQ", "NOTE"}, *const wCv[] = {"PITCH", "SEQ", "CTL1A", "CTL2A", "CTL1B", "CTL2B"}, *const wLock[] = {"FREE", "TEMPO"}, *const wKeys[] = {"ALL", "SPLIT", "TURN"}, *const wAfter[] = {"STOPS", "1/4", "1/2", "1 BAR", "2 BARS"};
constexpr int Afters = 5; constexpr float AfterSixteenths[Afters] = {0, 4, 8, 16, 32};
enum : int { InOsc, InGates, InCounters, InShift, InMux, InCh1, InCh2, InCh3, InFx, InMenu, InKeys, InSeq1, InSeq2, InSections };

// The outputs: in full, as recipes call them, their cables' colour. The order is LunaOut's.
struct Out { const char *name, *call; uint32_t colour; };
const Out Outs[LunaOuts] = {
  {"OSC 1", "osc1", 0xe8503c}, {"OSC 2", "osc2", 0xf07a3a}, {"OSC 3", "osc3", 0xf0a83c}, {"OSC 4", "osc4", 0xe8cc44}, {"OSC 5", "osc5", 0xc2d84a}, {"PAD 1", "pad1", 0xf0eee8}, {"PAD 2", "pad2", 0xd4d4d0}, {"PAD 3", "pad3", 0xb8bab8},
  {"NOT 1", "not1", 0x9a8cf0}, {"NOT 2", "not2", 0x7f72dc}, {"XOR 1", "xor1", 0xd870d8}, {"XOR 2", "xor2", 0xb858c0}, {"AND 1", "and1", 0xf08ab0}, {"AND 2", "and2", 0xd86a94},
  {"BIN 1", "bin1", 0x58c8f0}, {"BIN 2", "bin2", 0x46b0e4}, {"BIN 3", "bin3", 0x3c98d4}, {"BIN 4", "bin4", 0x3480c4}, {"RING 1", "ring1", 0x58e0b0}, {"RING 2", "ring2", 0x4cd0a0}, {"RING 3", "ring3", 0x40bc90}, {"RING 4", "ring4", 0x38a880}, {"RING 5", "ring5", 0x309470},
  {"SR 1.1", "sr1.1", 0x8cd860}, {"SR 1.2", "sr1.2", 0x7cc850}, {"SR 1.3", "sr1.3", 0x6cb444}, {"SR 1.4", "sr1.4", 0x5ca03a}, {"SR 2.1", "sr2.1", 0xc8a070}, {"SR 2.2", "sr2.2", 0xb89060}, {"SR 2.3", "sr2.3", 0xa48052}, {"SR 2.4", "sr2.4", 0x907046}, {"MUX", "mux", 0xffffff}};
const char *const InCalls[LunaIns] = {"not1", "not2", "xor1.a", "xor1.b", "xor2.a", "xor2.b", "and1.a", "and1.b", "and2.a", "and2.b", "bin.clk", "bin.rst", "ring.clk", "ring.rst", "sr1.clk", "sr1.rst", "sr1.dat", "sr2.clk", "sr2.rst", "sr2.dat", "mux.s0", "mux.s1", "mux.d0", "mux.d1", "mux.d2", "mux.d3", "cv1", "cv2", "mix1", "mix2", "mix3", "lpg1", "lpg2", "lpg3"};
const char *const InNames[LunaIns] = {"NOT 1 IN", "NOT 2 IN", "XOR 1 IN A", "XOR 1 IN B", "XOR 2 IN A", "XOR 2 IN B", "AND 1 IN A", "AND 1 IN B", "AND 2 IN A", "AND 2 IN B", "BIN CLK", "BIN RST", "RING CLK", "RING RST", "SR 1 CLK", "SR 1 RST", "SR 1 DAT", "SR 2 CLK", "SR 2 RST", "SR 2 DAT", "MUX S0", "MUX S1", "MUX D0", "MUX D1", "MUX D2", "MUX D3", "CV 1", "CV 2", "MIX 1", "MIX 2", "MIX 3", "LPG 1", "LPG 2", "LPG 3"};
const char *const InLabels[LunaIns] = {"IN", "IN", "A", "B", "A", "B", "A", "B", "A", "B", "CLK", "RST", "CLK", "RST", "CLK", "RST", "DAT", "CLK", "RST", "DAT", "S0", "S1", "D0", "D1", "D2", "D3", "CV1", "CV2", "MIX", "MIX", "MIX", "LPG", "LPG", "LPG"};

struct Table {
  std::vector<VaultParam> q; std::vector<VaultSection> section; std::deque<std::string> said;
  const char *say(const std::string &s) { said.push_back(s); return said.back().c_str(); }
  void knob(const std::string &id, const std::string &name, const std::string &label, int s, float def, float roam, uint8_t unit = VuPercent, int notches = 0, uint32_t col = White) { VaultParam p; p.id = say(id); p.name = say(name); p.label = say(label); p.section = uint8_t(s); p.control = VcKnob; p.unit = unit; p.def = def; p.colour = col; p.roam = roam; p.notches = uint16_t(notches); q.push_back(p); }
  template <size_t N> void choice(const std::string &id, const std::string &name, const std::string &label, int s, const char *const (&w)[N], int def, float roam) { VaultParam p; p.id = say(id); p.name = say(name); p.label = say(label); p.section = uint8_t(s); p.control = VcSwitch; p.steps = uint8_t(N); p.unit = VuWords; p.def = at(int(N), def); p.words = w; p.roam = roam; q.push_back(p); }
  void jack(int in, int s) { VaultParam p; p.id = say(std::string(InCalls[in]) + ".in"); p.name = InNames[in]; p.label = InLabels[in]; p.section = uint8_t(s); p.control = VcJack; p.steps = LunaPlaces; p.unit = VuWords; p.def = at(LunaPlaces, 0); p.roam = .5f; q.push_back(p); }
  Table() {
    const auto n = [](int k) { return std::to_string(k + 1); };
    for (int k = 0; k < 5; ++k) knob("o" + n(k), "OSC " + n(k), "OSC" + n(k), InOsc, .5f, .3f, VuHz, k < 2 ? 74 : 0, Gold); for (int k = 2; k < 5; ++k) choice("o" + n(k) + ".div", "OSC " + n(k) + " DIV", "DIV", InOsc, wDiv, 1, 0); jack(LiCv1, InOsc); jack(LiCv2, InOsc);
    for (int i = LiNot1; i <= LiMuxD3; ++i) jack(i, i < LiBinClock ? InGates : i < LiSr1Clock ? InCounters : i < LiMuxS0 ? InShift : InMux);
    for (int c = 0; c < 3; ++c) { const int s = InCh1 + c; const std::string i = "ch" + n(c) + ".", m = "CHANNEL " + n(c) + " "; jack(LiMix1 + c, s); jack(LiLpg1 + c, s); choice(i + "trig", m + "TRIG", "TRIG", s, wTrig, 0, .3f); knob(i + "rel", m + "RELEASE", "REL", s, .5f, .6f, VuSeconds); knob(i + "tilt", m + "TILT", "TILT", s, .5f, .6f, VuBipolar); knob(i + "vol", m + "VOLUME", "VOL", s, c ? 0.f : .7f, .3f); knob(i + "pan", m + "PAN", "PAN " + n(c), s, .5f, .6f, VuBipolar); }
    for (int f = 0; f < 2; ++f) { const std::string i = f ? "fxb" : "fxa", m = f ? "FX B" : "FX A"; choice(i, m, m, InFx, wFx, 0, .5f); knob(i + ".1", m + " CTL1", f ? "B CTL1" : "CTL1", InFx, .5f, .6f); knob(i + ".2", m + " CTL2", f ? "B CTL2" : "CTL2", InFx, .5f, .6f); knob(i + ".wet", m + " WET", f ? "B WET" : "A WET", InFx, f ? .5f : 1, .4f, VuPercent, 10); } knob("mix", "FX MIX", "MIX", InFx, 0, .5f);
    choice("scale", "SCALE", "SCALE", InMenu, wScale, 0, .2f); choice("root", "ROOT", "ROOT", InMenu, wRoot, 0, .2f);
    for (int k = 0; k < 3; ++k) choice("lpg" + n(k) + ".from", "LPG " + n(k) + " FROM", "LPG " + n(k), InMenu, wLpg, 0, 0); for (int k = 0; k < 3; ++k) choice("pad" + n(k) + ".from", "PAD " + n(k) + " FROM", "PAD " + n(k), InMenu, wPad, 0, 0);
    for (int k = 0; k < 2; ++k) choice("o" + n(k) + ".from", "OSC " + n(k) + " FROM", "OSC " + n(k), InMenu, wPitch, 0, 0); for (int k = 0; k < 2; ++k) choice("cv" + n(k) + ".to", "CV " + n(k) + " TO", "CV " + n(k), InMenu, wCv, 0, 0);
    for (int k = 0; k < 2; ++k) knob("len" + n(k), "SEQ " + n(k) + " LENGTH", "STEPS " + n(k), InMenu, 15 / 63.f, .2f, VuPercent, 63);
    choice("lock", "LOW OSCILLATORS", "LOW OSC", InKeys, wLock, 1, 0); choice("keys", "KEYS TO PADS", "KEYS", InKeys, wKeys, 0, .2f); choice("after", "AFTER THE KEYS", "AFTER", InKeys, wAfter, 0, 0); knob("velo", "VELOCITY", "VELOCITY", InKeys, .5f, 0); knob("volume", "VOLUME", "VOLUME", InKeys, .7f, 0);
    for (int s = 0; s < 2; ++s) for (int k = 0; k < LunaSteps; ++k) knob("s" + n(s) + "." + n(k), "SEQ " + n(s) + " STEP " + n(k), "", InSeq1 + s, .5f / 37, .3f, VuHz, 74, Gold);
    static const char *const names[InSections] = {"OSCILLATORS", "GATES", "COUNTERS", "SHIFT REGISTERS", "MULTIPLEXER", "CHANNEL 1", "CHANNEL 2", "CHANNEL 3", "EFFECTS", "MENU", "KEYS", "SEQUENCE 1", "SEQUENCE 2"};
    for (int s = 0; s < InSections; ++s) { int first = -1, count = 0; for (int k = 0; k < int(q.size()); ++k) if (q[size_t(k)].section == s) { if (first < 0) first = k; ++count; } section.push_back({names[s], first, count}); }
    // control changes: what the hand turns most has the usual ones, the rest whatever is free; cables and steps none
    int next = 12; const auto give = [&](int k, int cc) { q[size_t(k)].cc = int16_t(cc); }; give(lnFx(0, LfCtl1), 74); give(lnFx(0, LfCtl2), 71); give(LnMix, 91); give(LnVolume, 25); for (int c = 0; c < 3; ++c) give(lnChannel(c, LcRelease), 72 + c * (c == 1 ? 1 : 2) - (c == 2 ? 1 : 0));
    const auto taken = [&](int cc) { for (auto &p : q) if (p.cc == cc) return true; return false; }; for (int k = 0; k < LnStep; ++k) { auto &p = q[size_t(k)]; if (p.control == VcJack || p.cc >= 0) continue; while (next < 105 && (!vaultCcFree(next) || taken(next))) ++next; if (next < 105) p.cc = int16_t(next++); }
  }
};
const Table &T() { static const Table t; return t; }
const VaultParam &P(int k) { return T().q[size_t(k)]; }
int S(const float *v, int k) { return vaultPlace(P(k), v[k]); }
int outOf(const std::string &s) { for (int k = 0; k < LunaOuts; ++k) if (s == Outs[k].call) return k; return -1; }
int inOf(std::string s) { if (s.size() > 3 && s.compare(s.size() - 3, 3, ".in") == 0) s.resize(s.size() - 3); for (int k = 0; k < LunaIns; ++k) if (s == InCalls[k]) return k; return -1; }
int inputAt(int k) { for (int i = 0; i < LunaIns; ++i) if (lnJack(i) == k) return i; return -1; }
int knobOf(float x) { return std::clamp(int(std::lround(x * float(LunaKnob))), 0, LunaKnob); }
float releaseTau(float x) { return .0025f * std::pow(400.f, x); }
bool locked(const float *v, int k) { return k >= LnOsc + 2 && k < LnOsc + 5 && S(v, LnLock) && S(v, LnDiv + k - LnOsc - 2) == 0; }

// ---- the front, off the maker's own picture: its columns and rows, then our menu and the two sequences beside it
constexpr float U(float x) { return 24 + (x - 62) * .955f; }
constexpr float W(float y) { return 92 + (y - 190) * .862f; }
constexpr float Rows[] = {190, 295, 398, 500, 605, 708, 812};
LnSpot outSpot(int o) {
  if (o < LoPad1) return {U(340), W(Rows[2 + o])}; if (o <= LoPad3) return {U(440 + 104 * float(o - LoPad1)), W(708)}; if (o <= LoNot2) return {U(o == LoNot1 ? 440 : 648), W(190)};
  if (o <= LoAnd2) return {U(648), W(Rows[1 + o - LoXor1])}; if (o < LoRing) return {U(750), W(Rows[2 + o - LoBin])}; if (o < LoSr1) return {U(855), W(Rows[2 + o - LoRing])}; if (o < LoSr2) return {U(957), W(Rows[3 + o - LoSr1])}; if (o < LoMux) return {U(1062), W(Rows[3 + o - LoSr2])}; return {U(1165), W(Rows[6])};
}
LnSpot menuSpot(int column, int row) { return {float(LunaMenuAt) + 68 + 132 * float(column), 96 + 82 * float(row)}; }
LnSpot spot(int k) {
  if (k < LnDiv) return {U(125), W(Rows[2 + k])}; if (k < LnCvJ) return {U(233), W(Rows[4 + k - LnDiv])}; if (k < LnGateJ) return {U(233), W(Rows[2 + k - LnCvJ])};
  if (k < LnChannel) {
    const int i = k - LnGateJ; if (i <= LiNot2) return {U(i ? 542 : 333), W(190)}; if (i < LiBinClock) { const int g = i - LiXor1A; return {U(g & 1 ? 542 : 440), W(Rows[1 + g / 2])}; }
    if (i <= LiBinReset) return {U(750), W(Rows[i - LiBinClock])}; if (i <= LiRingReset) return {U(855), W(Rows[i - LiRingClock])}; if (i <= LiSr1Data) return {U(957), W(Rows[i - LiSr1Clock])}; if (i <= LiSr2Data) return {U(1062), W(Rows[i - LiSr2Clock])}; return {U(1165), W(Rows[i - LiMuxS0])};
  }
  if (k < LnFx) { const int c = (k - LnChannel) / LunaChannelKeys, i = (k - LnChannel) % LunaChannelKeys; if (i == LcPanning) return menuSpot(3, 5 + c); return {U(1268 + 103.5f * float(c)), W(Rows[i])}; }
  if (k == lnFx(0, LfCtl1)) return {U(1268), W(812)}; if (k == lnFx(0, LfCtl2)) return {U(1371.5f), W(812)}; if (k == LnMix) return {U(1475), W(812)};
  if (k == lnFx(0, LfKind)) return menuSpot(0, 1); if (k == lnFx(0, LfWet)) return menuSpot(1, 1); if (k < LnMix) return menuSpot(k - lnFx(1, LfKind), 2);
  switch (k) { case LnScale: return menuSpot(0, 0); case LnRoot: return menuSpot(1, 0); case LnLock: return menuSpot(2, 0); case LnKeys: return menuSpot(3, 0); case LnAfter: return menuSpot(2, 1); case LnVelocity: return menuSpot(3, 1); case LnVolume: return menuSpot(3, 3); default: break; }
  if (k < LnPad) return menuSpot(k - LnLpg, 5); if (k < LnPitch) return menuSpot(k - LnPad, 6); if (k < LnCvTo) return menuSpot(k - LnPitch, 3); if (k < LnLength) return menuSpot(k - LnCvTo, 4); if (k < LnLock) return menuSpot(k - LnLength, 7);
  const int i = k - LnStep, q = i / LunaSteps, s = i % LunaSteps; return {float(LunaStepsAt) + 30 + 56 * float(s % 16), 118 + 320 * float(q) + 74 * float(s / 16)};
}
void placed(int k, float &x, float &y) { const auto s = spot(k); x = s.x; y = s.y; }

// ---- what goes up and down, as far as the cables tell: LOW, HIGH, or it moves. Loops of registers start from nothing and are followed round
enum : uint8_t { IsLow, IsHigh, IsMoving };
std::array<uint8_t, LunaOuts> follow(const float *v) {
  std::array<uint8_t, LunaOuts> o{}; for (int k = LoOsc1; k <= LoPad3; ++k) o[size_t(k)] = IsMoving; std::array<int, LunaIns> from; for (int i = 0; i < LunaIns; ++i) from[size_t(i)] = lnPlug(v, lnJack(i));
  const auto in = [&](int i) { const int p = from[size_t(i)]; return p < 0 ? uint8_t(IsLow) : o[size_t(p)]; };
  for (int turn = 0; turn < 12; ++turn) {
    const auto was = o; const auto flip = [](uint8_t a) { return a == IsMoving ? a : uint8_t(a == IsLow ? IsHigh : IsLow); }; o[LoNot1] = flip(in(LiNot1)); o[LoNot2] = flip(in(LiNot2));
    for (int g = 0; g < 2; ++g) { const uint8_t a = in(LiXor1A + 2 * g), b = in(LiXor1B + 2 * g); const bool same = from[size_t(LiXor1A + 2 * g)] == from[size_t(LiXor1B + 2 * g)]; o[size_t(LoXor1 + g)] = same ? uint8_t(IsLow) : a == IsMoving || b == IsMoving ? uint8_t(IsMoving) : uint8_t(a != b); const uint8_t c = in(LiAnd1A + 2 * g), d = in(LiAnd1B + 2 * g); o[size_t(LoAnd1 + g)] = c == IsLow || d == IsLow ? uint8_t(IsLow) : c == IsHigh ? d : d == IsHigh ? c : uint8_t(IsMoving); }
    const bool bin = in(LiBinClock) == IsMoving && from[LiBinClock] != from[LiBinReset], ring = in(LiRingClock) == IsMoving && from[LiRingClock] != from[LiRingReset]; for (int k = 0; k < 4; ++k) o[size_t(LoBin + k)] = bin ? IsMoving : IsLow; for (int k = 0; k < 5; ++k) o[size_t(LoRing + k)] = ring ? uint8_t(IsMoving) : uint8_t(k ? IsLow : IsHigh);
    for (int g = 0; g < 2; ++g) { const int c = g ? LiSr2Clock : LiSr1Clock; const bool runs = in(c) == IsMoving && in(c + 2) != IsLow && from[size_t(c)] != from[size_t(c + 1)]; for (int k = 0; k < 4; ++k) o[size_t((g ? LoSr2 : LoSr1) + k)] = runs ? IsMoving : IsLow; }
    { const uint8_t a = in(LiMuxS0), b = in(LiMuxS1); bool moves = false; int seen = -1; for (int k = 0; k < 4; ++k) { if ((a == IsLow && (k & 1)) || (a == IsHigh && !(k & 1)) || (b == IsLow && (k & 2)) || (b == IsHigh && !(k & 2))) continue; const uint8_t d = in(LiMuxD0 + k); if (d == IsMoving || (seen >= 0 && seen != d)) moves = true; seen = d; } o[LoMux] = moves ? uint8_t(IsMoving) : uint8_t(std::max(seen, 0)); }
    if (o == was) break;
  }
  return o;
}
// What is heard: the channels that are up, what they are made of, back through every cable. A bit an output.
bool channelHeard(const float *v, int c) { return v[lnChannel(c, LcVolume)] > .03f; }
uint64_t heardOf(const float *v) {
  uint64_t on = 0; const auto take = [&](int out) { if (out >= 0) on |= 1ull << out; }; for (int c = 0; c < 3; ++c) if (channelHeard(v, c)) { const int m = lnPlug(v, lnJack(LiMix1 + c)), l = lnPlug(v, lnJack(LiLpg1 + c)); take(m < 0 ? LoOsc3 + c : m); take(l < 0 && S(v, LnLpg + c) == LgPad ? LoPad1 + c : l); }
  const auto from = [&](int a, int b) { for (int i = a; i <= b; ++i) take(lnPlug(v, lnJack(i))); };
  for (uint64_t was = ~0ull; was != on;) { was = on; const auto has = [&](int a, int n) { return (on >> a & ((1ull << n) - 1)) != 0; };
    for (int g = 0; g < 2; ++g) { if (has(LoNot1 + g, 1)) from(LiNot1 + g, LiNot1 + g); if (has(LoXor1 + g, 1)) from(LiXor1A + 2 * g, LiXor1B + 2 * g); if (has(LoAnd1 + g, 1)) from(LiAnd1A + 2 * g, LiAnd1B + 2 * g); if (has(LoOsc1 + g, 1) || S(v, LnCvTo + g) >= LcCtl1A || S(v, LnLpg) == LgSeq1 + g || S(v, LnLpg + 1) == LgSeq1 + g || S(v, LnLpg + 2) == LgSeq1 + g) from(LiCv1 + g, LiCv1 + g); }
    if (has(LoBin, 4)) from(LiBinClock, LiBinReset); if (has(LoRing, 5)) from(LiRingClock, LiRingReset); if (has(LoSr1, 4)) from(LiSr1Clock, LiSr1Data); if (has(LoSr2, 4)) from(LiSr2Clock, LiSr2Data); if (has(LoMux, 1)) from(LiMuxS0, LiMuxD3); }
  return on;
}
bool sequenceHeard(const float *v, int q) { if (S(v, LnPitch + q) == LpSeq && (heardOf(v) >> (LoOsc1 + q) & 1)) return true; return false; }
int lengthOf(float x) { return 1 + int(std::lround(std::clamp(x, 0.f, 1.f) * 63)); }
bool opensItself(const float *v, int c) {   // its gate is a cable's, or the menu's, not a key's: the key is held while it plays
  const int l = lnPlug(v, lnJack(LiLpg1 + c)); if (l >= 0) return l < LoPad1 || l > LoPad3; const int from = S(v, LnLpg + c); return from >= LgDrone && from <= LgClock;
}
bool idle(const float *v, int k) {
  const uint64_t on = heardOf(v); const auto has = [&](int a, int n = 1) { return (on >> a & ((1ull << n) - 1)) != 0; };
  if (k == LnVolume || k == LnVelocity || k == LnAfter || k == LnKeys) return true; if (k < LnDiv) return !has(LoOsc1 + k) || (k < 2 && S(v, LnPitch + k) != LpKnob); if (k < LnCvJ) return !has(LoOsc3 + k - LnDiv);
  if (k >= LnChannel && k < LnFx) return !channelHeard(v, (k - LnChannel) / LunaChannelKeys);
  if (k >= LnFx && k < LnMix) { const int f = (k - LnFx) / LunaFxKeys; return v[LnMix] < .02f || ((k - LnFx) % LunaFxKeys != LfKind && S(v, lnFx(f, LfKind)) == LxNone); } if (k == LnMix) return S(v, lnFx(0, LfKind)) == LxNone && S(v, lnFx(1, LfKind)) == LxNone;
  if (k >= LnStep) { const int q = (k - LnStep) / LunaSteps; return !sequenceHeard(v, q) || (k - LnStep) % LunaSteps >= lengthOf(v[LnLength + q]); } if (k == LnLength || k == LnLength + 1) return !sequenceHeard(v, k - LnLength); return false;
}
bool fixed(const float *, int k) { return k < LnCvJ || k >= LnStep || k == LnLength || k == LnLength + 1; }   // (pitches, lengths)
bool fine(const float *v) {   // one channel at least with something in it that moves, and a gate that opens
  const auto o = follow(v); for (int c = 0; c < 3; ++c) { if (v[lnChannel(c, LcVolume)] < .2f) continue; const int m = lnPlug(v, lnJack(LiMix1 + c)), l = lnPlug(v, lnJack(LiLpg1 + c)); if (m >= LoPad1 && m <= LoPad3) continue; if (m >= 0 && o[size_t(m)] != IsMoving) continue; if (l < 0 ? S(v, LnLpg + c) != LgNone : o[size_t(l)] != IsLow) return true; } return false;
}
void moved(VaultPatch &p, int k) {
  float *v = p.v.data(); const auto snap = [&](int o) {   // an oscillator kept to the tempo goes by note values: a press is the next one
    if (!locked(v, o)) return; const float own = at(LunaLocks, std::clamp(int(v[o] * float(LunaLocks)), 0, LunaLocks - 1)), off = v[o] - own; const bool press = std::fabs(std::fabs(off) - .01f) < .0052f || std::fabs(std::fabs(off) - .04f) < .0052f; v[o] = k == o && press ? std::clamp(own + std::copysign(1.f / LunaLocks, off), at(LunaLocks, 0), at(LunaLocks, LunaLocks - 1)) : own; };
  if ((k >= LnOsc + 2 && k < LnDiv) || (k >= LnDiv && k < LnCvJ) || k == LnLock) for (int o = LnOsc + 2; o < LnDiv; ++o) if (k == o || k >= LnDiv) snap(o);
}

// ---- the recipes: "osc1>xor1.a/bin.clk" cables; "1 MIX GATE T|S RELEASE TILT VOL PAN" a channel whole, GATE an output or the menu's word;
// "o3 1/16" in time, "o4 90hz" a pitch; "seq1 0 3 7" steps of the scale; "fxa NAME CTL1 CTL2 WET"; the menu's words by name.
enum : uint8_t { PhHeld, PhBass, PhLead, PhKeys, PhHit, PhSlow, Phrases };
struct LnRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_luna_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_luna_loudness.inc"
static_assert(sizeof LunaLoudness == Count, "a loudness for each recipe");
std::vector<std::string> faults;
template <size_t N> int wordOf(const char *const (&w)[N], const std::string &s) { const auto bare = [](std::string q) { q.erase(std::remove(q.begin(), q.end(), ' '), q.end()); return q; }; for (size_t k = 0; k < N; ++k) if (bare(w[k]) == s) return int(k); return -1; }
void read(int r, float *v) {
  const auto &q = Recipes[r]; const auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); }; v[LnVolume] = float(LunaLoudness[r]) * .01f; const auto place = [&](int k, int n, const std::string &s) { if (n < 0) fault("what is " + s); else v[k] = vaultAt(P(k), n); };
  struct Tuned { int osc; float hz; }; std::vector<Tuned> tuned; std::string t; std::stringstream all(q.text); std::vector<std::pair<int, std::vector<int>>> seqs;
  while (std::getline(all, t, ',')) {
    std::stringstream l(t); std::vector<std::string> w; for (std::string s; l >> s;) w.push_back(s); if (w.empty()) continue; const std::string &k = w[0]; const size_t n = w.size();
    if (const size_t arrow = k.find('>'); arrow != std::string::npos) { const int o = outOf(k.substr(0, arrow)); std::stringstream to(k.substr(arrow + 1)); for (std::string d; std::getline(to, d, '/');) { const int i = inOf(d); if (o < 0 || i < 0) fault("no cable " + t); else v[lnJack(i)] = at(LunaPlaces, o + 1); } continue; }
    if (k.size() == 1 && k[0] >= '1' && k[0] <= '3') {
      if (n < 7) { fault("not whole: " + t); continue; } const int c = k[0] - '1'; if (w[1] != "-") { const int o = outOf(w[1]); if (o < 0) fault("no output " + w[1]); else v[lnJack(LiMix1 + c)] = at(LunaPlaces, o + 1); }
      if (const int g = outOf(w[2]); g >= 0) v[lnJack(LiLpg1 + c)] = at(LunaPlaces, g + 1); else { std::string s = w[2]; for (char &x : s) x = char(x >= 'a' && x <= 'z' ? x - 32 : x); place(LnLpg + c, wordOf(wLpg, s), t); }
      v[lnChannel(c, LcTrig)] = at(2, w[3] == "T"); char *e = nullptr; const float time = std::strtof(w[4].c_str(), &e) * (std::strcmp(e, "ms") ? 1.f : .001f); if (std::strcmp(e, "ms") && std::strcmp(e, "s")) fault("no time: " + t);
      v[lnChannel(c, LcRelease)] = std::clamp(std::log(std::max(time / 3, .0025f) / .0025f) / std::log(400.f), 0.f, 1.f); const float tilt = float(std::atof(w[5].c_str())), vol = float(std::atof(w[6].c_str())), pan = n > 7 ? float(std::atof(w[7].c_str())) : 0.f; if (std::fabs(tilt) > 100 || vol < 0 || vol > 100 || std::fabs(pan) > 100) fault("too far: " + t); v[lnChannel(c, LcTilt)] = .5f + tilt * .005f; v[lnChannel(c, LcVolume)] = vol * .01f; v[lnChannel(c, LcPanning)] = .5f + pan * .005f; continue;
    }
    if (n < 2) { fault("what is " + t); continue; }
    if (k == "seq1" || k == "seq2") { std::vector<int> s; for (size_t i = 1; i < n; ++i) s.push_back(std::atoi(w[i].c_str())); seqs.push_back({k[3] - '1', s}); continue; }
    if (k == "fxa" || k == "fxb") { const int f = k[2] - 'a', kind = wordOf(wFx, w[1]); place(lnFx(f, LfKind), kind, t); if (n < 4) { fault("not whole: " + t); continue; } v[lnFx(f, LfCtl1)] = float(std::atof(w[2].c_str())) * .01f; v[lnFx(f, LfCtl2)] = float(std::atof(w[3].c_str())) * .01f; v[lnFx(f, LfWet)] = n > 4 ? float(std::atof(w[4].c_str())) * .1f : f && (kind == LxDelay || kind == LxReverb) ? .5f : 1.f; continue; }
    if (k == "mix") { v[LnMix] = float(std::atof(w[1].c_str())) * .01f; continue; } if (k == "scale") { place(LnScale, wordOf(wScale, w[1]), t); continue; } if (k == "root") { place(LnRoot, wordOf(wRoot, w[1]), t); continue; } if (k == "keys") { place(LnKeys, wordOf(wKeys, w[1]), t); continue; } if (k == "after") { place(LnAfter, wordOf(wAfter, w[1]), t); continue; }
    if (k == "p1" || k == "p2") { place(LnPitch + k[1] - '1', wordOf(wPitch, w[1]), t); continue; } if (k == "cv1.to" || k == "cv2.to") { const int i = k[2] - '1', to = wordOf(wCv, w[1]); place(LnCvTo + i, to, t); if (to == LcSeq) v[LnPitch + i] = at(LunaPitchFroms, LpSeq); continue; } if (k.size() == 9 && k.compare(0, 3, "lpg") == 0 && k[3] >= '1' && k[3] <= '3') { place(LnLpg + k[3] - '1', wordOf(wLpg, w[1]), t); continue; }
    if (k.size() == 2 && k[0] == 'o' && k[1] >= '1' && k[1] <= '5') {
      const int o = k[1] - '1'; char *e = nullptr; const float x = std::strtof(w[1].c_str(), &e); if (!std::strcmp(e, "hz")) { tuned.push_back({o, x}); continue; } std::string s = w[1]; int p = -1; for (int i = 0; i < LunaLocks; ++i) { std::string b = lunaLockName(i); b.erase(std::remove(b.begin(), b.end(), ' '), b.end()); if (b == s) p = i; }
      if (o < 2 || p < 0) fault("no time " + t); else { v[LnDiv + o - 2] = at(3, 0); v[LnOsc + o] = at(LunaLocks, p); } continue;
    }
    fault("what is " + t);
  }
  const int scale = S(v, LnScale), root = S(v, LnRoot), notes = lunaScaleSteps(scale);
  for (auto &[s, what] : seqs) { if (what.size() > size_t(LunaSteps)) { fault("a sequence too long"); continue; } v[LnLength + s] = float(what.size() - 1) / 63; for (size_t i = 0; i < what.size(); ++i) { if (what[i] < 0 || what[i] >= notes) fault("a step outside its scale"); v[lnStep(s, int(i))] = (float(std::clamp(what[i], 0, notes - 1)) + .5f) / float(notes); } }
  for (auto &[o, hz] : tuned) {
    if (o < 2) { float best = 1e9f; for (int i = 0; i <= 74; ++i) { const float x = float(i) / 74, off = std::fabs(std::log2(float(lunaOscMilli(knobOf(x), scale, root)) * .001f / hz)); if (off < best - 1e-5f) { best = off; v[LnOsc + o] = x; } } if (best > .03f) fault("no such note: " + std::to_string(hz)); continue; }
    int range = 2; while (range > 0 && float(lunaWideMilli(0, range)) * .001f > hz) --range; int a = 0, b = LunaKnob; while (a < b) { const int m = (a + b) / 2; if (float(lunaWideMilli(m, range)) * .001f < hz) a = m + 1; else b = m; } if (std::fabs(std::log2(float(lunaWideMilli(a, range)) * .001f / hz)) > .03f) fault("no such pitch: " + std::to_string(hz)); v[LnDiv + o - 2] = at(3, range); v[LnOsc + o] = float(a) / LunaKnob;
  }
  if (!fine(v)) fault("nothing in it sounds");
}
// ---- what they are heard with. Most of them play by themselves: a key held, and down again now and then
const VaultPhraseNote nHeld[] = {{0,62,48,100,20},{64,62,53,100,50}};
const VaultPhraseNote nBass[] = {{0,3,36,116,0},{6,1,36,84,0},{8,2,48,100,0},{11,3,43,96,0},{16,3,36,112,0},{20,1,46,90,0},{22,2,43,102,0},{26,2,41,92,0},{32,3,34,116,0},{38,1,34,84,0},{40,2,46,100,0},{43,3,41,96,0},{48,3,39,112,0},{52,1,51,90,0},{54,2,46,102,0},{58,4,43,96,40}};
const VaultPhraseNote nLead[] = {{0,7,60,100,20},{8,3,67,90,0},{12,3,65,96,0},{16,10,63,104,60},{28,3,58,88,0},{32,7,60,100,20},{40,3,70,104,0},{44,3,67,92,0},{48,14,65,100,80}};
const VaultPhraseNote nKeys[] = {{0,2,60,106,0},{3,2,67,84,0},{6,2,63,96,0},{10,2,70,100,0},{12,3,65,86,0},{16,2,58,108,0},{19,2,65,84,0},{22,2,62,96,0},{26,5,67,98,0}};
const VaultPhraseNote nHit[] = {{0,1,48,120,0},{3,1,50,88,0},{4,1,49,104,0},{6,1,48,90,0},{8,1,48,118,0},{10,1,50,84,0},{12,1,49,110,0},{14,1,50,80,0},{15,1,50,94,0},{16,1,48,120,0},{19,1,50,88,0},{20,1,49,104,0},{23,1,48,96,0},{26,1,48,112,0},{28,1,49,110,0},{30,2,50,98,0}};
const VaultPhraseNote nSlow[] = {{0,46,48,92,30},{48,30,55,88,60},{80,44,51,96,80}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nHeld, 128), PH(nBass, 64), PH(nLead, 64), PH(nKeys, 32), PH(nHit, 32), PH(nSlow, 128)};
#undef PH
uint32_t scopes(int r) {
  const auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) { case PhBass: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhKeys: return b({VqArp, VqOstinato, VqLead}); case PhHit: return b({VqPercussion, VqOstinato}); case PhSlow: return b({VqDrone, VqLead}); default: return b({VqDrone}); }
}
float rise(const float *v) { for (int c = 0; c < 3; ++c) if (channelHeard(v, c) && !opensItself(v, c)) return 0; return 2.5f; }   // (a machine that plays itself is given the time to)

// ---- the draws. What belongs together goes over together: a channel's shape, an effect with its settings, a sequence with its scale
int any(const VaultParents &p, int n) { return std::min(n - 1, int(p.chance() * float(n))); }
void over(float *v, const float *from, int first, int count) { std::copy(from + first, from + first + count, v + first); }
int someOutput(const float *v, const VaultParents &p, bool slow) {   // one that moves. slow: no oscillator and no pad, so that a gate has a rhythm of its own
  const auto o = follow(v); for (int tries = 0; tries < 40; ++tries) { const int k = any(p, LunaOuts); if (o[size_t(k)] == IsMoving && !(k >= LoPad1 && k <= LoPad3) && !(slow && k < LoPad1)) return k; } return -1;
}
bool rewire(float *v, const VaultParents &p, int first, int count) {   // one cable or two of these goes to another output
  bool did = false; for (int n = 1 + any(p, 2), tries = 0; n > 0 && tries < 20; ++tries) { const int k = first + any(p, count), in = inputAt(k); if (in < 0) continue; const int o = someOutput(v, p, in >= LiLpg1); if (o < 0 || o == lnPlug(v, k)) continue; v[k] = at(LunaPlaces, o + 1); did = true; --n; } return did;
}
void newSequence(float *v, int q, const VaultParents &p) {   // two or four cells that come back, one of them changed at the end: a line, not a walk
  const int notes = lunaScaleSteps(S(v, LnScale)), octave = std::max(3, int(std::lround(notes / (notes > 30 ? 3. : 3.1)))), cell = p.chance() < .7f ? 4 : 3, cells = p.chance() < .5f ? 2 : 4; int a[4]; for (int &x : a) x = any(p, octave + 1); a[0] = p.chance() < .8f ? 0 : a[0]; const int base = q ? std::min(octave, notes - octave - 1) : 0;
  for (int i = 0; i < cell * cells; ++i) { int s = a[i % cell]; if (i / cell == cells - 1 && i % cell >= cell - 2) s = any(p, octave + 1); v[lnStep(q, i)] = (float(std::clamp(base + s, 0, notes - 1)) + .5f) / float(notes); } v[LnLength + q] = float(cell * cells - 1) / 63;
}
void cross(float *v, const VaultParents &p) {
  for (int c = 0; c < 3; ++c) if (p.chance() < .4f) over(v, p.other(p.chance() < .8f), lnChannel(c, LcRelease), 2);
  for (int f = 0; f < 2; ++f) if (p.chance() < .5f) { const float *o = p.other(p.chance() < .5f); over(v, o, lnFx(f, 0), LunaFxKeys); if (!f && o[LnMix] > .1f) v[LnMix] = o[LnMix]; }
  if (p.chance() < .5f) { const float *o = p.other(true); for (int k : {2, 3, 4}) if (S(v, LnDiv + k - 2) && S(o, LnDiv + k - 2)) { v[LnOsc + k] = o[LnOsc + k]; v[LnDiv + k - 2] = o[LnDiv + k - 2]; } } if (p.chance() < .4f) { const float *o = p.other(true); over(v, o, LnOsc, 2); }
  for (int q = 0; q < 2; ++q) if (S(v, LnPitch + q) == LpSeq && p.chance() < .6f) newSequence(v, q, p);
  if (p.chance() < .55f) rewire(v, p, LnGateJ, LnChannel - LnGateJ); if (p.chance() < .35f) { const int c = any(p, 3); if (opensItself(v, c)) rewire(v, p, lnChannel(c, LcLpgJ), 1); }
}
bool redraw(float *v, int section, const VaultParents &p) {
  const auto &s = T().section[size_t(section)];
  if (section >= InGates && section <= InMux) { if (p.chance() < .5f) { const float *o = p.other(p.chance() < .6f); over(v, o, s.first, s.count); } else rewire(v, p, s.first, s.count); return true; }
  if (section >= InCh1 && section <= InCh3) { const float *o = p.other(true); const int from = LnChannel + any(p, 3) * LunaChannelKeys; for (int i = LcTrig; i < LunaChannelKeys; ++i) if (i != LcVolume || o[from + i] > .3f) v[s.first + i] = o[from + i]; if (p.chance() < .6f) rewire(v, p, s.first + (p.chance() < .5f || !opensItself(v, section - InCh1) ? int(LcMixJ) : int(LcLpgJ)), 1); return true; }
  if (section == InSeq1 || section == InSeq2) { newSequence(v, section - InSeq1, p); return true; }
  if (section == InOsc) { const float *o = p.other(p.chance() < .5f); for (int k = 0; k < 5; ++k) { if (k >= 2 && (S(v, LnDiv + k - 2) == 0) != (S(o, LnDiv + k - 2) == 0)) continue; v[LnOsc + k] = o[LnOsc + k]; if (k >= 2) v[LnDiv + k - 2] = o[LnDiv + k - 2]; } return true; }   // (a clock stays a clock)
  if (section == InFx) { const float *o = p.other(p.chance() < .4f); over(v, o, s.first, s.count); if (v[LnMix] < .3f) v[LnMix] = .3f + .4f * p.chance(); return true; }
  if (section == InMenu) { const float *o = p.other(p.chance() < .5f); v[LnScale] = o[LnScale]; v[LnRoot] = at(12, any(p, 12)); for (int q = 0; q < 2; ++q) if (sequenceHeard(v, q)) newSequence(v, q, p); return true; }   // (where things come from stays: it is what the patch is)
  return false;
}
bool redrawPin(float *v, int k, const VaultParents &p) {
  if (locked(v, k)) { const int had = std::clamp(int(v[k] * float(LunaLocks)), 0, LunaLocks - 1), by = 1 + std::min(LunaLocks - 2, int(p.chance() * float(LunaLocks - 1))); v[k] = at(LunaLocks, (had + by) % LunaLocks); return true; }   // (kept to the tempo: another note value)
  if (P(k).control != VcJack) return false; const int o = someOutput(v, p, inputAt(k) >= LiLpg1); if (o >= 0) v[k] = at(LunaPlaces, o + 1); return true; }
VaultSway sway(int k) {   // what the SEQUENCER and the stick may move: never a pitch, a cable, a level
  if (P(k).steps || fixed(nullptr, k)) return {}; if (k >= LnChannel && k < LnFx) { switch ((k - LnChannel) % LunaChannelKeys) { case LcRelease: return {1, .3f}; case LcTilt: return {1, .35f}; case LcPanning: return {.5f, .4f}; default: return {}; } }
  if (k == lnFx(0, LfCtl1) || k == lnFx(0, LfCtl2) || k == lnFx(1, LfCtl1) || k == lnFx(1, LfCtl2)) return {1.4f, .3f}; if (k == LnMix) return {.6f, .2f}; return {};
}
std::string number(const char *f, double x) { char b[32]; std::snprintf(b, sizeof b, f, x); return b; }
std::string hertz(double h) { return h < 100 ? number("%.1f Hz", h) : h < 1000 ? number("%.0f Hz", h) : number("%.2f kHz", h / 1000); }
std::string noteText(const float *v, int knob) { const double h = double(lunaOscMilli(knob, S(v, LnScale), S(v, LnRoot))) * .001; const int s = S(v, LnScale); return s <= LsMinor5 ? noteName(std::clamp(int(std::lround(69 + 12 * std::log2(h / 440))), 0, 127)) : hertz(h); }
std::string words(const VaultPatch &q, int k) {
  const float *v = q.v.data(), x = v[k]; if (P(k).control == VcJack) { const int s = lnPlug(v, k); if (s >= 0) return Outs[s].name; const int n = lnNormal(k); return n < 0 ? "(NOTHING)" : std::string("(") + Outs[n].name + ")"; }
  if (k < LnOsc + 2) return S(v, LnPitch + k) == LpNote ? "(KEYS)" : S(v, LnPitch + k) == LpSeq ? "(SEQ)" : noteText(v, knobOf(x)); if (k < LnDiv) return locked(v, k) ? lunaLockName(lunaLocked(knobOf(x))) : hertz(double(lunaWideMilli(knobOf(x), S(v, LnDiv + k - 2))) * .001);
  if (k >= LnStep) return noteText(v, knobOf(x)); if (k == LnLength || k == LnLength + 1) return std::to_string(lengthOf(x)); if (k == lnFx(0, LfWet) || k == lnFx(1, LfWet)) return std::to_string(int(std::lround(x * 10)));
  if (k >= LnChannel && k < LnFx && (k - LnChannel) % LunaChannelKeys == LcRelease) { const float s = 3 * releaseTau(x); return s < 1 ? number("%.0f ms", s * 1000) : number("%.1f s", s); } return "";
}
} // namespace
int lnPlug(const float *v, int jack) { return std::clamp(int(v[jack] * float(LunaPlaces)), 0, LunaPlaces - 1) - 1; }
int lnNormal(int jack) { const int i = inputAt(jack); return i >= LiMix1 && i <= LiMix3 ? LoOsc3 + i - LiMix1 : i >= LiLpg1 && i <= LiLpg3 ? LoPad1 + i - LiLpg1 : -1; }
int lnPlaceOf(const float *v, int k) { return S(v, k); }
int lunaScaleSteps(int scale) { static const int n[LunaScales] = {37, 22, 22, 16, 16, 22, 28, 46, 52, 37}; return n[std::clamp(scale, 0, int(LunaScales) - 1)]; }
float lunaAfter(int place) { return AfterSixteenths[std::clamp(place, 0, Afters - 1)]; }
bool lunaMoves(const float *v, int out) { return out >= 0 && out < LunaOuts && follow(v)[size_t(out)] == IsMoving; }
LnSpot lnSpot(int k) { return spot(k); }
bool lunaStill(const float *v) {
  const uint64_t on = heardOf(v); const auto has = [&](int o) { return (on >> o & 1) != 0; };
  for (int k = 0; k < 3; ++k) if (has(LoOsc3 + k) && S(v, LnDiv + k) == 0) return false;   // (an oscillator in its low range is a clock)
  if (has(LoBin + 3)) return false;   // (a low note by sixteen comes as strokes)
  for (int c = 0; c < 3; ++c) if (channelHeard(v, c) && lnPlug(v, lnJack(LiLpg1 + c)) < 0) { const int from = S(v, LnLpg + c); if (from == LgSeq1 || from == LgSeq2 || from == LgClock) return false; }
  for (int k = 0; k < 2; ++k) if (sequenceHeard(v, k) || lnPlug(v, lnJack(LiCv1 + k)) >= 0) return false;
  for (int f = 0; f < 2; ++f) if (S(v, lnFx(f, LfKind)) == LxDelay && v[LnMix] > .02f) return false;
  return (has(LoOsc1) && S(v, LnPitch) == LpNote) || (has(LoOsc1 + 1) && S(v, LnPitch + 1) == LpNote);
}
const std::vector<int> &lunaStillRecipes() { static const std::vector<int> all = [] { std::vector<int> r; VaultPatch p; for (int k = 0; k < Count; ++k) { const std::string f = Recipes[k].family; if (f != "DRONES" && f != "LOGIC NOISE" && f != "SLOW LOGIC") continue; vaultRecall(p, VmLuna, k); if (lunaStill(p.v.data())) r.push_back(k); } return r; }(); return all; }
bool lunaStillDraw(VaultPatch &p, int recipe, uint32_t seed) {
  const auto &all = lunaStillRecipes(); if (all.empty()) return false; if (!seed) seed = 1; if (recipe < 0) recipe = all[size_t((uint64_t(seed) * 2654435761u >> 9) % all.size())]; if (std::find(all.begin(), all.end(), recipe) == all.end()) return false;
  for (uint32_t k = 0; k < 12; ++k) { vaultDraw(p, VmLuna, recipe, (seed + k * 40503u) | 1u); if (lunaStill(p.v.data())) return true; } vaultRecall(p, VmLuna, recipe); return true;
}
const char *lunaCtlName(int effect, int which) {
  static const char *const n[LunaEffects][2] = {{"CTL1", "CTL2"}, {"DRIVE", "TONE"}, {"TIME", "FEEDBACK"}, {"COLOUR", "DECAY"}, {"RESON", "CUTOFF"}, {"RESON", "CUTOFF"}, {"RESON", "CUTOFF"}, {"RESON", "CUTOFF"}, {"RESON", "CUTOFF"}, {"RESON", "CUTOFF"}, {"DAMPING", "TIME"}, {"MANGLE", "RATE"}, {"RATE", "DEPTH"}, {"RATE", "DEPTH"}}; return n[std::clamp(effect, 0, int(LunaEffects) - 1)][which & 1];
}
LunaSettings lunaSettings(const float *v) {
  LunaSettings s; for (int i = 0; i < LunaIns; ++i) s.from[size_t(i)] = int8_t(lnPlug(v, lnJack(i))); for (int k = 0; k < 5; ++k) s.osc[size_t(k)] = int16_t(knobOf(v[LnOsc + k])); for (int k = 0; k < 3; ++k) s.range[size_t(k)] = uint8_t(S(v, LnDiv + k));
  for (int c = 0; c < 3; ++c) { const size_t i = size_t(c); s.trigger[i] = uint8_t(S(v, lnChannel(c, LcTrig))); s.release[i] = v[lnChannel(c, LcRelease)]; s.tilt[i] = v[lnChannel(c, LcTilt)]; const float a = v[lnChannel(c, LcVolume)]; s.volume[i] = a * a; s.pan[i] = v[lnChannel(c, LcPanning)]; s.lpgFrom[i] = uint8_t(S(v, LnLpg + c)); s.padFrom[i] = uint8_t(S(v, LnPad + c)); }
  for (int f = 0; f < 2; ++f) { const size_t i = size_t(f); s.effect[i] = uint8_t(S(v, lnFx(f, LfKind))); s.wet[i] = uint8_t(std::lround(v[lnFx(f, LfWet)] * 10)); s.ctl[i] = {{int16_t(knobOf(v[lnFx(f, LfCtl1)])), int16_t(knobOf(v[lnFx(f, LfCtl2)]))}}; s.pitchFrom[i] = uint8_t(S(v, LnPitch + f)); s.cvTo[i] = uint8_t(S(v, LnCvTo + f)); s.steps[i] = uint8_t(lengthOf(v[LnLength + f])); for (int k = 0; k < LunaSteps; ++k) s.step[i][size_t(k)] = int16_t(knobOf(v[lnStep(f, k)])); }
  s.mix = v[LnMix]; s.scale = uint8_t(S(v, LnScale)); s.root = uint8_t(S(v, LnRoot)); s.locked = S(v, LnLock) == 1; return s;
}
bool lunaThere() { return true; }
const std::vector<std::string> &lunaRecipeFaults() { return faults; }
const VaultPhrase &vaultLunaPhrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultLuna() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); static std::array<VaultSource, LunaOuts> o; for (int k = 0; k < LunaOuts; ++k) { const auto s = outSpot(k); o[size_t(k)] = {Outs[k].name, s.x, s.y, Outs[k].colour}; }
    const auto &t = T(); VaultMachine k; k.name = "LUNA"; k.maker = "AFTER NEUTRAL LABS"; k.years = "2026"; k.voices = "LOGIC, 1 KEY"; k.param = t.q.data(); k.params = int(t.q.size()); k.section = t.section.data(); k.sections = int(t.section.size()); k.recipe = r.data(); k.recipes = Count; k.start = LnOsc; k.source = o.data(); k.sources = LunaOuts;
    k.read = read; k.moved = moved; k.place = placed; k.text = words; k.sway = sway; k.idle = idle; k.cross = cross; k.scopes = scopes; k.fixed = fixed; k.rise = rise; k.fine = fine; k.redraw = redraw; k.redrawPin = redrawPin; k.reach = 8; return k; }();
  return m;
}
static_assert(LunaParams <= VaultParamsMax && LnFx == 57 && LunaParams == 213);
} // namespace amalthea
