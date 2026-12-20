// SPDX-License-Identifier: GPL-3.0-or-later
// The ARP 2600's panel as a table, what is wired behind it, its outputs, and how its recipes are written (docs/VAULT.md).
#include "vault_arp2600.hpp"
#include "vault_dsp.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace amalthea {
namespace {
constexpr uint32_t White = 0xeceae4, Orange = 0xe8772a, Grey = 0x8fa3b4, Red = 0xc83a34, Black = 0x23262a;
const char *const wOff[] = {"OFF", "ON"}, *const wRange[] = {"x 10", "x 100", "x 1000"}, *const wRing[] = {"AUDIO", "DC"}, *const wVco[] = {"AUDIO", "L F"}, *const wVcf[] = {"4012", "4072"}, *const wGate[] = {"KEYBOARD", "S/H GATE"};
const char *const wTrig[] = {"SINGLE", "MULTIPLE"}, *const wRepeat[] = {"OFF", "KEYS", "ALWAYS"}, *const wKey[] = {"LAST", "LOWEST", "HIGHEST"};
constexpr float at(int steps, int place) { return (float(place) + .5f) / float(steps); }
constexpr float Unison = float(ArpUnison) / float(ArpNotches);

const VaultParam Table[] = {
  {"pre", "PREAMP GAIN", "GAIN", 0, VcKnob, false, 0, VuPercent, 0, Grey, 12, nullptr, 0.6f},
  {"pre.range", "PREAMP RANGE", "RANGE", 0, VcSwitch, false, 3, VuWords, at(3, 1), Black, 13, wRange, 0.3f},
  {"pre.in", "PREAMP IN", "", 0, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"ef", "ENVELOPE FOLLOWER LEVEL", "", 1, VcLever, false, 0, VuPercent, 0, Orange, 14, nullptr, 0.5f},
  {"ef.in", "ENVELOPE FOLLOWER IN", "", 1, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"rm.dc", "RING MODULATOR INPUT", "", 2, VcSwitch, false, 2, VuWords, at(2, 0), Black, 15, wRing, 0.4f},
  {"rm.a", "RING MODULATOR VCO 1", "", 2, VcLever, false, 0, VuPercent, 1, Orange, 16, nullptr, 0.4f},
  {"rm.b", "RING MODULATOR VCO 2", "", 2, VcLever, false, 0, VuPercent, 1, Orange, 17, nullptr, 0.4f},
  {"rm.a.in", "RING MODULATOR IN 1", "", 2, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"rm.b.in", "RING MODULATOR IN 2", "", 2, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v1", "VCO 1 FREQUENCY", "FREQUENCY", 3, VcLever, false, 0, VuHz, Unison, White, 18, nullptr, 0.5f, 120},
  {"v1.fine", "VCO 1 FINE TUNE", "FINE", 3, VcLever, false, 0, VuBipolar, 0.5f, White, 19, nullptr, 0.04f},
  {"v1.lf", "VCO 1 RANGE", "", 3, VcSwitch, false, 2, VuWords, at(2, 0), Black, 20, wVco, 0.3f},
  {"v1.sh", "VCO 1 FM, S/H", "", 3, VcLever, false, 0, VuPercent, 0, Grey, 21, nullptr, 0.5f},
  {"v1.eg", "VCO 1 FM, ADSR", "", 3, VcLever, false, 0, VuPercent, 0, Grey, 22, nullptr, 0.25f},
  {"v1.fm", "VCO 1 FM, VCO 2", "", 3, VcLever, false, 0, VuPercent, 0, Grey, 23, nullptr, 0.5f},
  {"v1.kbd.in", "VCO 1 KBD CV IN", "", 3, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v1.sh.in", "VCO 1 FM IN 1", "", 3, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v1.eg.in", "VCO 1 FM IN 2", "", 3, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v1.fm.in", "VCO 1 FM IN 3", "", 3, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v2", "VCO 2 FREQUENCY", "FREQUENCY", 4, VcLever, false, 0, VuHz, Unison, White, 24, nullptr, 0.5f, 120},
  {"v2.fine", "VCO 2 FINE TUNE", "FINE", 4, VcLever, false, 0, VuBipolar, 0.5f, White, 26, nullptr, 0.04f},
  {"v2.pw", "VCO 2 PULSE WIDTH", "WIDTH", 4, VcLever, false, 0, VuPercent, 0.5f, White, 27, nullptr, 0.4f},
  {"v2.lf", "VCO 2 RANGE", "", 4, VcSwitch, false, 2, VuWords, at(2, 0), Black, 28, wVco, 0.3f},
  {"v2.sh", "VCO 2 FM, S/H", "", 4, VcLever, false, 0, VuPercent, 0, Grey, 29, nullptr, 0.5f},
  {"v2.eg", "VCO 2 FM, ADSR", "", 4, VcLever, false, 0, VuPercent, 0, Grey, 30, nullptr, 0.25f},
  {"v2.fm", "VCO 2 FM, VCO 1", "", 4, VcLever, false, 0, VuPercent, 0, Grey, 31, nullptr, 0.5f},
  {"v2.pwm", "VCO 2 PULSE WIDTH MODULATION", "", 4, VcLever, false, 0, VuPercent, 0, Grey, 33, nullptr, 0.6f},
  {"v2.kbd.in", "VCO 2 KBD CV IN", "", 4, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v2.sh.in", "VCO 2 FM IN 1", "", 4, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v2.eg.in", "VCO 2 FM IN 2", "", 4, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v2.fm.in", "VCO 2 FM IN 3", "", 4, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v2.pwm.in", "VCO 2 PULSE WIDTH IN", "", 4, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v3", "VCO 3 FREQUENCY", "FREQUENCY", 5, VcLever, false, 0, VuHz, Unison, White, 34, nullptr, 0.5f, 120},
  {"v3.fine", "VCO 3 FINE TUNE", "FINE", 5, VcLever, false, 0, VuBipolar, 0.5f, White, 35, nullptr, 0.04f},
  {"v3.pw", "VCO 3 PULSE WIDTH", "WIDTH", 5, VcLever, false, 0, VuPercent, 0.5f, White, 36, nullptr, 0.4f},
  {"v3.lf", "VCO 3 RANGE", "", 5, VcSwitch, false, 2, VuWords, at(2, 0), Black, 37, wVco, 0.3f},
  {"v3.sh", "VCO 3 FM, NOISE", "", 5, VcLever, false, 0, VuPercent, 0, Grey, 39, nullptr, 0.5f},
  {"v3.eg", "VCO 3 FM, ADSR", "", 5, VcLever, false, 0, VuPercent, 0, Grey, 40, nullptr, 0.25f},
  {"v3.fm", "VCO 3 FM, VCO 2", "", 5, VcLever, false, 0, VuPercent, 0, Grey, 41, nullptr, 0.5f},
  {"v3.kbd.in", "VCO 3 KBD CV IN", "", 5, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v3.sh.in", "VCO 3 FM IN 1", "", 5, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v3.eg.in", "VCO 3 FM IN 2", "", 5, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"v3.fm.in", "VCO 3 FM IN 3", "", 5, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"cut", "VCF FREQUENCY", "FREQUENCY", 6, VcLever, false, 0, VuHz, 0.5f, White, 74, nullptr, 0.35f},
  {"cut.fine", "VCF FINE TUNE", "FINE", 6, VcLever, false, 0, VuBipolar, 0.5f, White, 42, nullptr, 0.1f},
  {"res", "VCF RESONANCE", "RESONANCE", 6, VcLever, false, 0, VuPercent, 0, Red, 71, nullptr, 0.5f},
  {"vcf", "VCF TYPE", "", 6, VcSwitch, false, 2, VuWords, at(2, 1), Black, 43, wVcf, 0.4f},
  {"f.rm", "VCF IN, RING MOD", "", 6, VcLever, false, 0, VuPercent, 0, Orange, 44, nullptr, 0.4f},
  {"f.v1", "VCF IN, VCO 1", "", 6, VcLever, false, 0, VuPercent, 0, Orange, 45, nullptr, 0.4f},
  {"f.v2", "VCF IN, VCO 2", "", 6, VcLever, false, 0, VuPercent, 0, Orange, 46, nullptr, 0.4f},
  {"f.v3", "VCF IN, VCO 3", "", 6, VcLever, false, 0, VuPercent, 0, Orange, 47, nullptr, 0.4f},
  {"f.ns", "VCF IN, NOISE", "", 6, VcLever, false, 0, VuPercent, 0, Orange, 48, nullptr, 0.4f},
  {"cut.eg", "VCF FROM ADSR", "", 6, VcLever, false, 0, VuPercent, 0, Grey, 49, nullptr, 0.4f},
  {"cut.fm", "VCF FROM VCO 2", "", 6, VcLever, false, 0, VuPercent, 0, Grey, 50, nullptr, 0.4f},
  {"f.rm.in", "VCF AUDIO IN 1", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"f.v1.in", "VCF AUDIO IN 2", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"f.v2.in", "VCF AUDIO IN 3", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"f.v3.in", "VCF AUDIO IN 4", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"f.ns.in", "VCF AUDIO IN 5", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"cut.kbd.in", "VCF KBD CV IN", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"cut.eg.in", "VCF CONTROL IN 1", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"cut.fm.in", "VCF CONTROL IN 2", "", 6, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"a", "ATTACK", "ATTACK", 7, VcLever, false, 0, VuSeconds, 0, Red, 73, nullptr, 0.6f},
  {"d", "DECAY", "DECAY", 7, VcLever, false, 0, VuSeconds, 0.45f, Red, 75, nullptr, 0.6f},
  {"s", "SUSTAIN", "SUSTAIN", 7, VcLever, false, 0, VuPercent, 0.6f, Red, 79, nullptr, 0.5f},
  {"r", "RELEASE", "RELEASE", 7, VcLever, false, 0, VuSeconds, 0.3f, Red, 72, nullptr, 0.6f},
  {"ar.a", "AR ATTACK", "ATTACK", 7, VcLever, false, 0, VuSeconds, 0, Red, 51, nullptr, 0.6f},
  {"ar.r", "AR RELEASE", "RELEASE", 7, VcLever, false, 0, VuSeconds, 0.3f, Red, 52, nullptr, 0.6f},
  {"gate", "GATE FROM", "", 7, VcSwitch, false, 2, VuWords, at(2, 0), Black, 53, wGate, 0.3f},
  {"start", "MANUAL START", "START", 7, VcSwitch, false, 2, VuWords, at(2, 0), Black, 54, wOff, 0},
  {"gate.in", "S/H GATE IN", "S/H GATE", 7, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"gain", "VCA INITIAL GAIN", "INITIAL GAIN", 8, VcLever, false, 0, VuPercent, 0, White, 55, nullptr, 0.1f},
  {"amp.f", "VCA IN, VCF", "", 8, VcLever, false, 0, VuPercent, 1, Orange, 56, nullptr, 0.2f},
  {"amp.rm", "VCA IN, RING MOD", "", 8, VcLever, false, 0, VuPercent, 0, Orange, 57, nullptr, 0.5f},
  {"amp.ar", "VCA FROM AR", "", 8, VcLever, false, 0, VuPercent, 1, Grey, 58, nullptr, 0.4f},
  {"amp.eg", "VCA FROM ADSR", "", 8, VcLever, false, 0, VuPercent, 0, Grey, 59, nullptr, 0.15f},
  {"amp.f.in", "VCA AUDIO IN 1", "", 8, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"amp.rm.in", "VCA AUDIO IN 2", "", 8, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"amp.ar.in", "VCA LINEAR IN", "", 8, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"amp.eg.in", "VCA EXP IN", "", 8, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"pan", "PAN", "PAN", 9, VcLever, false, 0, VuBipolar, 0.5f, White, 10, nullptr, 0.3f},
  {"mix.f", "MIXER, VCF", "", 9, VcLever, false, 0, VuPercent, 0, Orange, 60, nullptr, 0.3f},
  {"mix.a", "MIXER, VCA", "", 9, VcLever, false, 0, VuPercent, 1, Orange, 61, nullptr, 0.2f},
  {"rev.l", "SPRING LEFT", "LEFT", 9, VcLever, false, 0, VuPercent, 0, Grey, 62, nullptr, 0.4f},
  {"rev.r", "SPRING RIGHT", "RIGHT", 9, VcLever, false, 0, VuPercent, 0, Grey, 63, nullptr, 0.4f},
  {"left.in", "LEFT IN", "L IN", 9, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"pan.in", "PAN IN", "PAN IN", 9, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"right.in", "RIGHT IN", "R IN", 9, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"mix.f.in", "MIXER IN 1", "", 9, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"mix.a.in", "MIXER IN 2", "", 9, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"rev.in", "SPRING IN", "", 9, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"porta", "PORTAMENTO", "PORTA", 10, VcLever, false, 0, VuSeconds, 0, White, 5, nullptr, 0.3f},
  {"trig", "TRIGGER", "TRIG", 10, VcSwitch, false, 2, VuWords, at(2, 1), Black, 67, wTrig, 0.3f},
  {"repeat", "REPEAT", "REPEAT", 10, VcSwitch, false, 3, VuWords, at(3, 0), Black, 68, wRepeat, 0.2f},
  {"lfo", "LFO SPEED", "LFO", 10, VcLever, false, 0, VuHz, 0.66f, White, 69, nullptr, 0.4f},
  {"vib.delay", "VIBRATO DELAY", "DELAY", 10, VcLever, false, 0, VuSeconds, 0.3f, White, 70, nullptr, 0.6f},
  {"vib", "VIBRATO DEPTH", "VIBR", 10, VcLever, false, 0, VuPercent, 0, White, 76, nullptr, 0.15f},
  {"vel.f", "VELOCITY TO VCF", "VEL F", 10, VcLever, false, 0, VuPercent, 0.4f, Grey, 77, nullptr, 0.5f},
  {"vel.a", "VELOCITY TO VCA", "VEL A", 10, VcLever, false, 0, VuPercent, 0.5f, Grey, 78, nullptr, 0.3f},
  {"prio", "KEY PRIORITY", "KEY", 10, VcSwitch, false, 3, VuWords, at(3, 0), Black, 80, wKey, 0},
  {"tune", "TUNING", "TUNE", 10, VcLever, false, 0, VuCents, 0.5f, White, 81, nullptr, 0, 120},
  {"vib.in", "VIBRATO IN", "VIB IN", 10, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"colour", "NOISE COLOUR", "COLOUR", 11, VcLever, false, 0, VuPercent, 1, White, 82, nullptr, 0.6f},
  {"noise", "NOISE LEVEL", "LEVEL", 11, VcLever, false, 0, VuPercent, 0.6f, Orange, 83, nullptr, 0.3f},
  {"vp2", "PROCESSOR 2, -10 V", "", 12, VcLever, false, 0, VuPercent, 0, Grey, 84, nullptr, 0.5f},
  {"vp4", "PROCESSOR 4, KBD CV", "", 12, VcLever, false, 0, VuPercent, 0, Grey, 85, nullptr, 0.5f},
  {"vp6", "PROCESSOR 6, +10 V", "", 12, VcLever, false, 0, VuPercent, 0, Grey, 86, nullptr, 0.5f},
  {"lag", "LAG TIME", "", 12, VcLever, false, 0, VuSeconds, 0, White, 87, nullptr, 0.5f},
  {"vp1.in", "PROCESSOR IN 1", "1", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"vp2.in", "PROCESSOR IN 2", "2", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"vp3.in", "PROCESSOR IN 3", "3", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"vp4.in", "PROCESSOR IN 4", "4", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"vp5.in", "PROCESSOR IN 5", "5", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"vp6.in", "PROCESSOR IN 6", "6", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"lag.in", "LAG IN", "7", 12, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"sh", "S/H LEVEL", "LEVEL", 13, VcLever, false, 0, VuPercent, 1, Orange, 88, nullptr, 0.3f},
  {"clock", "CLOCK RATE", "RATE", 13, VcLever, false, 0, VuHz, 0.5f, White, 89, nullptr, 0.4f},
  {"sh.in", "S/H IN", "IN", 13, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"clock.in", "EXT CLOCK IN", "EXT CLK", 13, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"sw.a.in", "SWITCH IN A", "A", 14, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"sw.b.in", "SWITCH IN B", "B", 14, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"sw.c.in", "SWITCH IN C", "C", 14, VcJack, false, ArpPlaces, VuWords, at(ArpPlaces, 0), Black, -1, nullptr, 0.5f},
  {"volume", "VOLUME", "VOLUME", 15, VcLever, false, 0, VuPercent, 0.8f, White, 25, nullptr, 0},
};
const ArpSpot Spots[] = {   // on the panel: where its middle is, how long its way, whether that goes across (thousandths of the panel's width, off ARP's own drawing)
  {66, 40, 34, 0}, {112, 40, 30, 0}, {13, 40, 16, 0}, {13.5, 225, 68, 0}, {13.5, 297, 16, 0}, {91.8, 228, 34, 0}, {65.7, 225, 68, 0}, {117.9, 225, 68, 0},
  {65.7, 297, 16, 0}, {117.9, 297, 16, 0}, {188, 31, 72, 1}, {188, 55, 72, 1}, {144, 240, 34, 0}, {170.1, 225, 68, 0}, {196.2, 225, 68, 0}, {222.3, 225, 68, 0},
  {144, 297, 16, 0}, {170.1, 297, 16, 0}, {196.2, 297, 16, 0}, {222.3, 297, 16, 0}, {304, 31, 72, 1}, {304, 55, 72, 1}, {304, 79, 72, 1}, {248.4, 240, 34, 0},
  {274.5, 225, 68, 0}, {300.6, 225, 68, 0}, {326.7, 225, 68, 0}, {352.8, 225, 68, 0}, {248.4, 297, 16, 0}, {274.5, 297, 16, 0}, {300.6, 297, 16, 0}, {326.7, 297, 16, 0},
  {352.8, 297, 16, 0}, {424, 31, 72, 1}, {424, 55, 72, 1}, {424, 79, 72, 1}, {378.9, 240, 34, 0}, {405, 225, 68, 0}, {431.1, 225, 68, 0}, {457.2, 225, 68, 0},
  {378.9, 297, 16, 0}, {405, 297, 16, 0}, {431.1, 297, 16, 0}, {457.2, 297, 16, 0}, {575, 31, 72, 1}, {575, 55, 72, 1}, {575, 79, 72, 1}, {505, 42, 40, 0},
  {483.3, 225, 68, 0}, {509.4, 225, 68, 0}, {535.5, 225, 68, 0}, {561.6, 225, 68, 0}, {587.7, 225, 68, 0}, {639.9, 225, 68, 0}, {666, 225, 68, 0}, {483.3, 297, 16, 0},
  {509.4, 297, 16, 0}, {535.5, 297, 16, 0}, {561.6, 297, 16, 0}, {587.7, 297, 16, 0}, {613.8, 297, 16, 0}, {639.9, 297, 16, 0}, {666, 297, 16, 0}, {693, 68, 72, 0},
  {719, 68, 72, 0}, {747, 68, 72, 0}, {774, 68, 72, 0}, {693, 225, 68, 0}, {772, 225, 68, 0}, {719, 253, 26, 0}, {719, 194, 20, 0}, {719, 297, 16, 0},
  {840, 31, 72, 1}, {796.5, 225, 68, 0}, {822.6, 225, 68, 0}, {848.7, 225, 68, 0}, {874.8, 225, 68, 0}, {796.5, 297, 16, 0}, {822.6, 297, 16, 0}, {848.7, 297, 16, 0},
  {874.8, 297, 16, 0}, {943, 52, 72, 1}, {900.9, 225, 68, 0}, {927, 225, 68, 0}, {956, 147, 72, 0}, {982, 147, 72, 0}, {905, 84, 16, 0}, {943, 84, 16, 0},
  {980, 84, 16, 0}, {900.9, 297, 16, 0}, {927, 297, 16, 0}, {953.1, 297, 16, 0}, {84, 410, 72, 0}, {102.6, 410, 44, 0}, {121.2, 410, 50, 0}, {139.8, 410, 72, 0},
  {158.4, 410, 72, 0}, {177, 410, 72, 0}, {195.6, 410, 72, 0}, {214.2, 410, 72, 0}, {232.8, 410, 50, 0}, {251.4, 410, 72, 0}, {270, 380, 16, 0}, {301, 410, 72, 0},
  {327, 410, 72, 0}, {454, 368, 66, 1}, {454, 395, 66, 1}, {454, 422, 66, 1}, {454, 449, 66, 1}, {533, 357, 16, 0}, {384, 368, 16, 0}, {533, 383, 16, 0},
  {384, 395, 16, 0}, {533, 411, 16, 0}, {384, 422, 16, 0}, {384, 449, 16, 0}, {627, 410, 72, 0}, {653, 410, 72, 0}, {587, 368, 16, 0}, {587, 449, 16, 0},
  {682, 374, 16, 0}, {682, 408, 16, 0}, {682, 449, 16, 0}, {745, 410, 72, 0}};
const VaultSection SectionTable[] = {
  {"PREAMPLIFIER", 0, 3}, {"ENVELOPE FOLLOWER", 3, 2}, {"RING MODULATOR", 5, 5}, {"VCO 1", 10, 10}, {"VCO 2", 20, 13}, {"VCO 3", 33, 11}, {"VCF", 44, 19}, {"ENVELOPES", 63, 9}, {"VCA", 72, 9}, {"MIXER, REVERB", 81, 11}, {"KEYBOARD", 92, 11}, {"NOISE", 103, 2}, {"VOLTAGE PROCESSORS", 105, 11}, {"SAMPLE & HOLD", 116, 4}, {"ELECTRONIC SWITCH", 120, 3}, {"VOLUME", 123, 1}};
static_assert(sizeof Table / sizeof *Table == Arp2600Params && sizeof Spots / sizeof *Spots == Arp2600Params && Arp2600Params <= VaultParamsMax);
constexpr int Sections = int(sizeof SectionTable / sizeof *SectionTable);

// The outputs, in the order of ArpSource: in full, short, as recipes call them, their wave, where they are, their cables' colour
struct Out { const char *name, *brief, *call; int wave; float x, y; uint32_t colour; };
const Out Outs[ArpSources] = {
  {"PREAMP", "PRE AMP", "pre", 0, 118, 84, 0xd8d4cc}, {"ENVELOPE FOLLOWER", "ENV FOLL", "ef", 0, 39.6f, 224, 0x6fc27a}, {"RING MODULATOR", "RING MOD", "rm", 0, 117, 136, 0xd95fb0},
  {"VCO 1 SAW", "VCO 1", "saw1", 1, 222, 112, 0xe8772a}, {"VCO 1 SQUARE", "VCO 1", "sq1", 2, 222, 157, 0xe8772a}, {"VCO 2 SAW", "VCO 2", "saw2", 1, 352, 112, 0xe8c53a}, {"VCO 2 TRIANGLE", "VCO 2", "tri2", 3, 325, 112, 0xe8c53a}, {"VCO 2 SINE", "VCO 2", "sin2", 4, 325, 157, 0xe8c53a}, {"VCO 2 PULSE", "VCO 2", "pul2", 5, 352, 157, 0xe8c53a},
  {"VCO 3 SAW", "VCO 3", "saw3", 1, 456, 112, 0xd8463c}, {"VCO 3 PULSE", "VCO 3", "pul3", 5, 456, 157, 0xd8463c}, {"VCF", "VCF", "vcf", 0, 667, 133, 0x4fa8e0}, {"ADSR", "ADSR", "adsr", 0, 771, 133, 0x6fc27a}, {"GATE", "GATE", "gate", 0, 745, 297, 0x9aa0a8}, {"TRIGGER", "TRIG", "trig", 0, 772, 297, 0x9aa0a8}, {"AR", "AR", "ar", 0, 745, 194, 0x8fdc9a},
  {"VCA", "VCA", "vca", 0, 876, 133, 0x4fa8e0}, {"LEFT OUT", "LEFT", "left", 0, 920, 25, 0xd8d4cc}, {"RIGHT OUT", "RIGHT", "right", 0, 970, 25, 0xd8d4cc}, {"SPRING", "SPRING", "rev", 0, 980, 250, 0xb08ae8},
  {"KBD CV", "KBD CV", "kbd", 0, 16, 371, 0xf0eee8}, {"UPPER VOICE", "UPPER", "upper", 0, 16, 397, 0xf0eee8}, {"LFO TRIANGLE", "LFO", "lfot", 3, 46, 371, 0x46c8b8}, {"LFO SQUARE", "LFO", "lfos", 2, 46, 397, 0x46c8b8}, {"VIBRATO", "VIB", "vib", 4, 46, 423, 0x46c8b8}, {"VELOCITY", "VELO", "vel", 0, 16, 423, 0xf0eee8}, {"PRESSURE", "PRESS", "press", 0, 16, 449, 0xf0eee8},
  {"NOISE", "NOISE GEN", "noise", 0, 352, 411, 0xa8a49c}, {"INVERTER 1", "INV 1", "inv1", 0, 559, 370, 0xb08ae8}, {"INVERTER 2", "INV 2", "inv2", 0, 559, 420, 0xb08ae8}, {"LAG", "LAG", "lag", 0, 559, 449, 0xb08ae8}, {"CLOCK", "CLOCK", "clk", 2, 587, 395, 0x9aa0a8}, {"S/H", "S/H OUT", "sh", 0, 587, 422, 0x46c8b8},
  {"SWITCH A", "SW A", "swa", 0, 708, 374, 0xd95fb0}, {"SWITCH B", "SW B", "swb", 0, 708, 408, 0xd95fb0}, {"SWITCH C", "SW C", "swc", 0, 708, 449, 0xd95fb0}, {"NOTHING", "OPEN", "open", 0, 46, 449, 0x606870}};
int callOf(const std::string &s) { for (int k = 0; k < ArpSources; ++k) if (s == Outs[k].call) return k; return -1; }

// ---- what reaches the ear: from the outputs back through every slider that is up
enum : int { MPre, MEf, MRing, M1, M2, M3, MVcf, MEnv, MVca, MMix, MKeys, MNoise, MVp1, MVp2, MLag, MSh, MSwitch, MSpring, Modules };
int moduleOf(int source) { switch (source) { case AsPreamp: return MPre; case AsFollower: return MEf; case AsRing: return MRing; case As1Saw: case As1Square: return M1; case As2Saw: case As2Tri: case As2Sine: case As2Pulse: return M2; case As3Saw: case As3Pulse: return M3; case AsVcf: return MVcf; case AsAdsr: case AsAr: case AsGate: case AsTrig: return MEnv; case AsVca: return MVca; case AsLeft: case AsRight: case AsMix: return MMix; case AsReverb: return MSpring; case AsKbd: case AsUpper: case AsLfoTri: case AsLfoSquare: case AsVibrato: case AsVelocity: case AsPressure: return MKeys; case AsNoise: return MNoise; case AsInv1: return MVp1; case AsInv2: return MVp2; case AsLag: return MLag; case AsClock: case AsSh: return MSh; case AsSwA: case AsSwB: case AsSwC: return MSwitch; default: return -1; } }
struct Way { int module, slider, jack; };   // slider -1: always whole
const Way Ways[] = {{MPre, ArPreGain, ArPreJ}, {MEf, ArEf, ArEfJ}, {MRing, ArRingA, ArRingAJ}, {MRing, ArRingB, ArRingBJ}, {M1, -1, Ar1KbdJ}, {M1, Ar1Sh, Ar1ShJ}, {M1, Ar1Adsr, Ar1AdsrJ}, {M1, Ar1Fm, Ar1FmJ}, {M2, -1, Ar2KbdJ}, {M2, Ar2Sh, Ar2ShJ}, {M2, Ar2Adsr, Ar2AdsrJ}, {M2, Ar2Fm, Ar2FmJ}, {M2, Ar2Pwm, Ar2PwmJ}, {M3, -1, Ar3KbdJ}, {M3, Ar3Sh, Ar3ShJ}, {M3, Ar3Adsr, Ar3AdsrJ}, {M3, Ar3Fm, Ar3FmJ},
  {MVcf, ArIn1, ArIn1J}, {MVcf, ArIn2, ArIn2J}, {MVcf, ArIn3, ArIn3J}, {MVcf, ArIn4, ArIn4J}, {MVcf, ArIn5, ArIn5J}, {MVcf, -1, ArCutKbdJ}, {MVcf, ArCutAdsr, ArCutAdsrJ}, {MVcf, ArCutFm, ArCutFmJ}, {MEnv, -2, ArGateJ}, {MVca, ArAmp1, ArAmp1J}, {MVca, ArAmp2, ArAmp2J}, {MVca, ArAmpLin, ArAmpLinJ}, {MVca, ArAmpExp, ArAmpExpJ}, {MMix, ArMix1, ArMix1J}, {MMix, ArMix2, ArMix2J}, {MMix, -1, ArPanJ}, {MMix, -1, ArLeftJ}, {MMix, -1, ArRightJ}, {MMix, -3, -1}, {MSpring, -1, ArRevJ},
  {MKeys, ArVibDepth, ArVibJ}, {MVp1, -1, ArVp1J}, {MVp1, ArVp2, ArVp2J}, {MVp1, -1, ArVp3J}, {MVp1, ArVp4, ArVp4J}, {MVp2, -1, ArVp5J}, {MVp2, ArVp6, ArVp6J}, {MLag, -1, ArLagJ}, {MSh, ArShLevel, ArShJ}, {MSh, -1, ArClockJ}, {MSwitch, -1, ArSwAJ}, {MSwitch, -1, ArSwBJ}, {MSwitch, -1, ArSwCJ}};
uint32_t heardOf(const float *v) {
  uint32_t on = 1u << MMix; for (bool more = true; more;) { more = false; for (auto &w : Ways) { if (!(on >> w.module & 1)) continue; int m; if (w.slider == -3) m = v[ArRevL] > .01f || v[ArRevR] > .01f ? int(MSpring) : -1; else { if (w.slider >= 0 && v[w.slider] < .015f) continue; if (w.slider == -2 && vaultPlace(Table[ArGateFrom], v[ArGateFrom]) == 0) continue; m = moduleOf(arpFrom(v, w.jack)); } if (m >= 0 && !(on >> m & 1)) { on |= 1u << m; more = true; } } } return on;
}
int moduleAt(int k) {
  if (k <= ArPreJ) return MPre; if (k <= ArEfJ) return MEf; if (k <= ArRingBJ) return MRing; if (k <= Ar1FmJ) return M1; if (k <= Ar2PwmJ) return M2; if (k <= Ar3FmJ) return M3; if (k <= ArCutFmJ) return MVcf; if (k <= ArGateJ) return MEnv; if (k <= ArAmpExpJ) return MVca; if (k <= ArRevJ) return k == ArRevL || k == ArRevR || k == ArRevJ ? int(MSpring) : int(MMix); if (k <= ArVibJ) return MKeys; if (k <= ArNoise) return MNoise;
  switch (k) { case ArVp2: case ArVp4: case ArVp1J: case ArVp2J: case ArVp3J: case ArVp4J: return MVp1; case ArVp6: case ArVp5J: case ArVp6J: return MVp2; case ArLag: case ArLagJ: return MLag; case ArShLevel: case ArShRate: case ArShJ: case ArClockJ: return MSh; case ArVolume: return MMix; default: return MSwitch; }
}
bool lf(const float *v, int k) { return vaultPlace(Table[k], v[k]) == 1; }
bool idle(const float *v, int k) {
  const uint32_t on = heardOf(v); if (!(on >> moduleAt(k) & 1)) return true; for (auto &w : Ways) if (w.slider == k && arpFrom(v, w.jack) == AsNone) return true;
  switch (k) { case Ar1Freq: return !lf(v, Ar1Range); case Ar2Freq: return !lf(v, Ar2Range); case Ar3Freq: return !lf(v, Ar3Range); case ArVibDelay: return v[ArVibDepth] < .02f; case ArLfo: { if (vaultPlace(Table[ArRepeat], v[ArRepeat])) return false; for (auto &w : Ways) if (w.jack >= 0) { const int s = arpFrom(v, w.jack); if ((s == AsLfoTri || s == AsLfoSquare) && (w.slider < 0 || v[w.slider] > .02f)) return false; } return v[ArVibDepth] < .02f; } case ArPorta: case ArVelVcf: case ArVelVca: return true; default: return false; }   // (these ask for a hand)
}
bool fixed(const float *v, int k) { return (k == Ar1Freq && !lf(v, Ar1Range)) || (k == Ar2Freq && !lf(v, Ar2Range)) || (k == Ar3Freq && !lf(v, Ar3Range)); }

// ---- the recipes. A slider by its travel, 0 to 100, a switch by its place, a VCO by semitones from middle C's unison, or in Hz
// (then it stands at L F); FINE in cents; times in ms or s; "jack<output" a cable. The rest is as the table has it.
enum : uint8_t { PhBass, PhLead, PhSeq, PhHit, PhDrone, PhSelf, PhArp, PhSlow, PhKeys, PhFunk, PhHold, Phrases };
struct ArpRecipe { const char *name, *family, *text; uint8_t phrase; };
#include "vault_arp2600_recipes.inc"
constexpr int Count = int(sizeof Recipes / sizeof *Recipes);
#include "vault_arp2600_loudness.inc"
static_assert(sizeof Arp2600Loudness == Count, "run tools/vault_loudness.py");
std::vector<std::string> faults;
float timeOf(int k, float x) { switch (k) { case ArA: return .434f * arpAttack(x); case ArD: case ArR: return 3 * arpDecay(x); case ArArA: case ArArR: return 3 * arpArTime(x); case ArPorta: return 3 * arpPorta(x); case ArLag: return arpLagTime(x); case ArVibDelay: return 2.5f * x; default: return 0; } }
float hzOf(int k, float x) { switch (k) { case Ar1Freq: case Ar2Freq: case Ar3Freq: return arpLowHz(x); case ArCut: return arpCutHz(x); case ArLfo: return arpLfoHz(x); case ArShRate: return arpClockHz(x); default: return 0; } }
float back(float (*f)(int, float), int k, float want) { float a = 0, b = 1; for (int n = 0; n < 24; ++n) { const float m = (a + b) / 2; (f(k, m) < want ? a : b) = m; } return (a + b) / 2; }
void read(int r, float *v) {
  const auto &q = Recipes[r]; v[ArVolume] = float(Arp2600Loudness[r]) * .01f; const char *c = q.text; auto fault = [&](const std::string &s) { faults.push_back(std::string(q.name) + ": " + s); };
  while (*c) {
    while (*c == ' ' || *c == ',') ++c; const char *b = c; while (*c && *c != ',') ++c; std::string t(b, c); while (!t.empty() && t.back() == ' ') t.pop_back(); if (t.empty()) continue;
    const size_t cable = t.find('<'), gap = t.find(' '); const std::string id = t.substr(0, cable != std::string::npos ? cable : gap); int k = -1; for (int p = 0; p < Arp2600Params; ++p) if (id == Table[p].id || (cable != std::string::npos && id + ".in" == Table[p].id)) k = p; if (cable != std::string::npos && k >= 0 && Table[k].control != VcJack) { k = -1; for (int p = 0; p < Arp2600Params; ++p) if (id + ".in" == Table[p].id) k = p; }
    if (k < 0 || (cable == std::string::npos && gap == std::string::npos)) { fault("no " + t); continue; }
    if (cable != std::string::npos) { const int s = callOf(t.substr(cable + 1)); if (s < 0) fault("no output " + t); else v[k] = at(ArpPlaces, s + 1); continue; }
    const std::string w = t.substr(gap + 1); char *e = nullptr; const float x = std::strtof(w.c_str(), &e); const std::string unit(e); const bool vco = k == Ar1Freq || k == Ar2Freq || k == Ar3Freq;
    if (e == w.c_str()) { fault("no number in " + t); continue; }
    if (unit == "hz") { if (hzOf(k, .5f) <= 0) fault("no Hz: " + t); v[k] = back(hzOf, k, x); if (vco) v[k == Ar1Freq ? Ar1Range : k == Ar2Freq ? Ar2Range : Ar3Range] = at(2, 1); } else if (unit == "ms" || unit == "s") { if (timeOf(k, .5f) <= 0) fault("no time: " + t); v[k] = back(timeOf, k, unit == "s" ? x : x * .001f); }
    else if (!unit.empty()) fault("what is " + t); else if (vco) { if (x < -ArpUnison || x > ArpNotches - ArpUnison) fault("too far: " + t); v[k] = (float(ArpUnison) + x) / float(ArpNotches); } else if (k == Ar1Fine || k == Ar2Fine || k == Ar3Fine || k == ArCutFine) v[k] = x == 0 ? .5f : .5f + .5f * std::copysign(std::min(1.f, .02f + .98f * std::fabs(x) / 540.f), x);
    else if (Table[k].steps) { if (x < 0 || x >= float(Table[k].steps)) fault("no place " + t); v[k] = at(Table[k].steps, int(x)); } else { if (x < 0 || x > 100) fault("too far: " + t); v[k] = std::clamp(x * .01f, 0.f, 1.f); }
  }
}

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C, a note at a time
const VaultPhraseNote nBass[] = {{0,5,36,108,0},{6,1,36,80,0},{8,3,48,98,0},{12,3,46,92,0},{16,6,39,106,0},{24,3,43,96,0},{28,3,46,88,0},{32,5,41,108,0},{38,1,41,80,0},{40,3,53,98,0},{44,3,51,92,0},{48,8,43,110,60},{57,2,43,84,0},{60,3,35,100,0}};
const VaultPhraseNote nLead[] = {{0,7,60,96,20},{8,3,63,86,0},{12,9,67,104,60},{22,2,65,84,0},{24,7,63,92,0},{32,3,58,90,0},{36,11,60,108,90},{48,3,70,98,0},{52,3,67,88,0},{56,7,68,100,30},{64,15,67,106,90},{80,3,63,86,0},{84,3,62,84,0},{88,7,60,92,40}};
const VaultPhraseNote nSeq[] = {{0,1,36,112,0},{2,1,48,84,0},{3,1,43,76,0},{4,1,51,100,0},{6,1,36,96,0},{7,1,55,78,0},{8,1,48,108,0},{10,1,46,84,0},{11,1,36,76,0},{12,1,58,104,0},{14,1,43,88,0},{15,1,48,74,0},{16,1,34,112,0},{18,1,46,84,0},{19,1,41,76,0},{20,1,50,100,0},{22,1,34,96,0},{23,1,53,78,0},{24,1,46,108,0},{26,1,44,84,0},{27,1,34,76,0},{28,1,56,104,0},{30,1,41,88,0},{31,1,46,74,0}};
const VaultPhraseNote nHit[] = {{0,2,48,116,0},{4,2,60,88,0},{6,1,48,74,0},{8,2,55,108,0},{12,2,48,96,0},{14,1,67,82,0},{16,2,43,116,0},{19,1,60,86,0},{22,2,51,94,0},{24,2,55,110,0},{28,1,72,90,0},{30,1,48,78,0}};
const VaultPhraseNote nDrone[] = {{0,94,36,84,40},{96,60,43,84,80}};
const VaultPhraseNote nSelf[] = {{0,62,48,96,30},{64,62,53,96,60}};
const VaultPhraseNote nArp[] = {{0,1,48,104,0},{2,1,55,84,0},{4,1,60,92,0},{6,1,63,80,0},{8,1,67,100,0},{10,1,63,82,0},{12,1,60,90,0},{14,1,55,78,0},{16,1,44,104,0},{18,1,51,84,0},{20,1,60,92,0},{22,1,63,80,0},{24,1,68,100,0},{26,1,63,82,0},{28,1,60,90,0},{30,1,51,78,0}};
const VaultPhraseNote nSlow[] = {{0,30,48,78,40},{32,14,55,84,60},{48,15,51,80,50},{64,28,60,88,90},{96,14,58,80,40},{112,15,53,84,70}};
const VaultPhraseNote nKeys[] = {{0,3,60,100,0},{4,2,63,86,0},{7,1,65,78,0},{8,4,67,104,0},{14,2,60,82,0},{16,3,58,98,0},{20,2,62,86,0},{24,5,65,100,0},{30,2,58,80,0},{32,3,56,100,0},{36,2,60,86,0},{39,1,63,80,0},{40,4,68,104,0},{46,2,67,84,0},{48,7,62,96,0},{56,6,55,92,0}};
const VaultPhraseNote nFunk[] = {{0,1,36,116,0},{3,1,48,84,0},{4,1,48,100,0},{7,1,36,78,0},{10,2,46,96,0},{13,1,48,108,0},{14,1,43,86,0},{16,1,36,116,0},{18,1,39,88,0},{19,1,48,80,0},{22,2,51,104,0},{26,1,48,92,0},{27,1,53,106,0},{30,2,54,112,0}};
const VaultPhraseNote nHold[] = {{0,26,48,108,40},{32,22,60,100,60},{64,18,43,112,0},{88,6,55,92,0}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nBass, 64), PH(nLead, 96), PH(nSeq, 32), PH(nHit, 32), PH(nDrone, 160), PH(nSelf, 128), PH(nArp, 32), PH(nSlow, 128), PH(nKeys, 64), PH(nFunk, 32), PH(nHold, 96)};

// A new tone out of several: a module comes whole, with its cables, so what it is patched to is taken along. The oscillators' tuning
// stays in the family; what moves them, and the filter, may come from anywhere.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int first, int last, const float *from) { std::copy(from + first, from + last + 1, v + first); };
  static const struct { int first, last; float often, near; } parts[] = {{Ar1Freq, Ar1FmJ, .35f, 1}, {Ar2Freq, Ar2PwmJ, .35f, 1}, {Ar3Freq, Ar3FmJ, .35f, 1}, {ArRingMode, ArRingBJ, .3f, .7f}, {ArIn1, ArIn5, .3f, .95f}, {ArRes, ArType, .45f, .5f}, {ArCutAdsr, ArCutFm, .4f, .75f}, {ArA, ArR, .45f, .85f}, {ArArA, ArArR, .35f, .85f}, {ArRevL, ArRevR, .4f, .5f}, {ArPorta, ArVibJ, .3f, .8f}, {ArColour, ArNoise, .3f, .6f}, {ArVp2, ArLagJ, .25f, .6f}, {ArShLevel, ArClockJ, .3f, .7f}, {Ar2Pwm, Ar2Pwm, .3f, .4f}, {Ar2PwmJ, Ar2PwmJ, .2f, .4f}, {ArCutFmJ, ArCutFmJ, .25f, .35f}, {ArCutFm, ArCutFm, .25f, .35f}};
  for (auto &q : parts) if (p.chance() < q.often) part(q.first, q.last, p.other(p.chance() < q.near));
}
std::string seconds(float s) { char b[16]; if (s < .0995f) std::snprintf(b, sizeof b, s < .00995f ? "%.1f ms" : "%.0f ms", double(s * 1000)); else std::snprintf(b, sizeof b, s < 1 ? "%.2f s" : "%.1f s", double(s)); return b; }
std::string hertz(float h) { char b[16]; if (h < 9.95f) std::snprintf(b, sizeof b, h < .995f ? "%.2f Hz" : "%.1f Hz", double(h)); else if (h < 1000) std::snprintf(b, sizeof b, "%.0f Hz", double(h)); else std::snprintf(b, sizeof b, "%.1f kHz", double(h) / 1000); return b; }
std::string words(const VaultPatch &p, int k) {
  const float x = p.v[size_t(k)], *v = p.v.data(); char b[24]; auto cents = [&](float c) { std::snprintf(b, sizeof b, "%+.0f cents", double(c)); return std::string(c > -.5f && c < .5f ? "0" : b); };
  if (Table[k].control == VcJack) { const int s = arpPlug(v, k); if (s >= 0) return Outs[s].name; const int n = arpNormal(k); return n < ArpSources ? std::string("(") + Outs[n].name + ")" : n == AsMinus ? "(-10 V)" : n == AsPlus ? "(+10 V)" : n == AsMix ? "(MIXER)" : "(OPEN)"; }
  switch (k) {
    case Ar1Freq: case Ar2Freq: case Ar3Freq: { if (lf(v, k == Ar1Freq ? Ar1Range : k == Ar2Freq ? Ar2Range : Ar3Range)) return hertz(arpLowHz(x)); const int n = arpNotch(x) - ArpUnison; if (!n) return "UNISON"; if (n % 12 == 0) std::snprintf(b, sizeof b, "%+d OCT", n / 12); else std::snprintf(b, sizeof b, "%+d SEMIS", n); return b; }
    case Ar1Fine: case Ar2Fine: case Ar3Fine: case ArCutFine: return cents(arpFine(x) * 1200); case ArTune: return cents(float(arpNotch(x) - ArpNotches / 2) * 1.6667f);
    case Ar2Pw: case Ar3Pw: return std::to_string(int(std::lround(10 + 80 * x))) + "%"; case ArCut: case ArLfo: case ArShRate: return hertz(hzOf(k, x)); case ArA: case ArD: case ArR: case ArArA: case ArArR: case ArLag: case ArVibDelay: return seconds(timeOf(k, x)); case ArPorta: return x <= 0 ? "OFF" : seconds(timeOf(k, x));
    case ArColour: return x < .02f ? "LOW" : x > .98f ? "WHITE" : std::fabs(x - .5f) < .02f ? "PINK" : ""; default: return "";
  }
}
void place(int k, float &x, float &y) { const auto &s = Spots[k]; x = 10 + 2.54f * s.x; y = 50 + 1.36f * s.y; }
VaultSway sway(int k) {   // what the SEQUENCER may move; pitches, cables and what opens the sound stay out
  if (Table[k].control == VcJack) return {};
  switch (k) {
    case Ar1Freq: case Ar2Freq: case Ar3Freq: case ArTune: case ArVolume: case ArManual: case ArGateFrom: case ArGain: case ArPriority: case ArTrig: case ArRepeat: case ArPreRange: case Ar1Range: case Ar2Range: case Ar3Range: case ArRingMode: return {};
    case Ar1Fine: case Ar2Fine: case Ar3Fine: return {.2f, .03f}; case ArCut: return {3, .14f}; case ArCutFine: return {.2f, .4f}; case ArRes: return {1.6f, .25f}; case ArType: return {.1f, 1}; case ArCutAdsr: return {1.6f, .16f}; case ArCutFm: return {.9f, .14f};
    case Ar1Sh: case Ar1Adsr: case Ar2Sh: case Ar2Adsr: case Ar3Adsr: return {.2f, .08f}; case Ar1Fm: case Ar2Fm: case Ar3Fm: case Ar3Sh: return {.4f, .12f}; case Ar2Pw: case Ar3Pw: return {1.3f, .25f}; case Ar2Pwm: return {1, .25f};
    case ArIn1: case ArIn2: case ArIn3: case ArIn4: case ArIn5: return {.7f, .22f}; case ArRingA: case ArRingB: return {.6f, .25f}; case ArA: case ArArA: return {.5f, .16f}; case ArD: case ArR: case ArArR: return {1, .18f}; case ArS: return {.7f, .25f};
    case ArAmp1: case ArAmpExp: case ArMix2: return {.15f, .06f}; case ArAmp2: case ArMix1: return {.4f, .2f}; case ArAmpLin: return {.4f, .15f}; case ArPan: return {.9f, .35f}; case ArRevL: case ArRevR: return {.5f, .25f}; case ArPorta: return {.4f, .25f}; case ArVibDepth: return {.3f, .12f}; case ArShRate: case ArLfo: return {.7f, .15f}; default: return {.5f, .2f};
  }
}
uint32_t scopes(int r) {
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, Count - 1)].phrase) {
    case PhBass: case PhFunk: return b({VqBass, VqOstinato}); case PhLead: return b({VqLead, VqOstinato}); case PhSeq: return b({VqOstinato, VqBass, VqArp}); case PhHit: return b({VqPercussion, VqOstinato}); case PhArp: return b({VqArp, VqOstinato, VqLead}); case PhSlow: return b({VqLead, VqDrone}); case PhKeys: return b({VqLead, VqArp, VqOstinato}); case PhHold: return b({VqPercussion, VqLead, VqDrone}); default: return b({VqDrone});
  }
}
} // namespace
int arpNormal(int j) {
  switch (j) {
    case ArEfJ: return AsPreamp; case ArRingAJ: return As1Saw; case ArRingBJ: return As2Sine; case Ar1KbdJ: case Ar2KbdJ: case Ar3KbdJ: case ArCutKbdJ: case ArVp4J: return AsKbd; case Ar1ShJ: case Ar2ShJ: return AsSh; case Ar1AdsrJ: case Ar2AdsrJ: case Ar3AdsrJ: case ArCutAdsrJ: case ArAmpExpJ: return AsAdsr; case Ar1FmJ: case Ar3FmJ: case ArCutFmJ: return As2Sine; case Ar2FmJ: return As1Square;
    case Ar2PwmJ: case Ar3ShJ: case ArIn5J: case ArShJ: return AsNoise; case ArIn1J: case ArAmp2J: return AsRing; case ArIn2J: return As1Square; case ArIn3J: return As2Pulse; case ArIn4J: return As3Saw; case ArGateJ: case ArClockJ: return AsClock; case ArAmp1J: case ArMix1J: return AsVcf; case ArAmpLinJ: return AsAr; case ArMix2J: return AsVca; case ArPanJ: case ArRevJ: return AsMix; case ArVibJ: return AsVibrato; case ArVp2J: return AsMinus; case ArVp6J: return AsPlus; case ArLagJ: return AsFollower;
    default: return AsNone;
  }
}
const ArpSpot &arpSpot(int k) { return Spots[std::clamp(k, 0, int(Arp2600Params) - 1)]; }
const char *arpBrief(int s) { return s >= 0 && s < ArpSources ? Outs[s].brief : s == AsMinus ? "-10 V" : s == AsPlus ? "+10 V" : s == AsMix ? "MIXER" : ""; }
int arpWave(int s) { return s >= 0 && s < ArpSources ? Outs[s].wave : 0; }
const std::vector<std::string> &arpRecipeFaults() { return faults; }
const VaultPhrase &vaultArp2600Phrase(int r) { return PhraseTable[Recipes[std::clamp(r, 0, Count - 1)].phrase]; }
const VaultMachine &vaultArp2600() {
  static const VaultMachine m = [] {
    static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, "", q.phrase}); static std::array<VaultSource, ArpSources> s; for (int k = 0; k < ArpSources; ++k) s[size_t(k)] = {Outs[k].name, 10 + 2.54f * Outs[k].x, 50 + 1.36f * Outs[k].y, Outs[k].colour};
    VaultMachine k; k.name = "ARP 2600"; k.maker = "ARP"; k.years = "1971"; k.voices = "1 VOICE"; k.param = Table; k.params = Arp2600Params; k.section = SectionTable; k.sections = Sections; k.recipe = r.data(); k.recipes = Count; k.start = ArCut; k.read = read; k.place = place; k.text = words; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; k.fixed = fixed; k.source = s.data(); k.sources = ArpSources; return k; }();
  return m;
}
} // namespace amalthea
