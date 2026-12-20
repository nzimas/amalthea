// SPDX-License-Identifier: GPL-3.0-or-later
// The CS-80's panel as a table, its TONE SELECTOR, and the recipes (docs/VAULT.md). Scales as on the panel: 0 to 10.
// The twenty-two tones are the maker's own, read off the diagrams of its manual (pages 28 to 30), to about a third of a mark.
#include "vault_cs80.hpp"
#include "vault_dsp.hpp"
#include <cstdio>
namespace amalthea {
namespace {
constexpr uint32_t Green = 0x12935c, Red = 0xc8283a, White = 0xe8e6e2, Grey = 0x9a9aa4, Yellow = 0xe0c52e, Black = 0x23262a;
const char *const wOff[] = {"OFF", "ON"}, *const wPedal[] = {"EXP", "EXP WAH"}, *const wFoot[] = {"OFF", "ON"}, *const wMode[] = {"I", "II"}, *const wGlide[] = {"PORTAMENTO", "GLISSANDO"};
const char *const wSub[] = {"SINE", "SAW DOWN", "SAW UP", "SQUARE", "NOISE", "EXT"}, *const wFeet[] = {"16'", "8'", "5 1/3'", "4'", "2 2/3'", "2'"};
const char *const wTone1[Cs80Tones] = {"STRING 1", "STRING 3", "BRASS 1", "FLUTE", "ELECTRIC PIANO", "CLAVICHORD 1", "HARPSICHORD 1", "ORGAN 1", "GUITAR 1", "FUNKY 1", "FUNKY 3", "PANEL"};
const char *const wTone2[Cs80Tones] = {"STRING 2", "STRING 4", "BRASS 2", "BRASS 3", "BASS", "CLAVICHORD 2", "HARPSICHORD 2", "ORGAN 2", "GUITAR 2", "FUNKY 2", "FUNKY 4", "PANEL"};
enum { SeLeft, SeEffect, SeVco1, SeVcf1, SeVca1, SeTouch1, SeVco2, SeVcf2, SeVca2, SeTouch2, SePitch, SeRing, SeSub, SeFeet, SeTone, SeMix, SeTouch, SeKeys, Sections };
constexpr float at(int steps, int place) { return (float(place) + .5f) / float(steps); }

#define ROW(n, N, V, F, A, T, c0, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10, c11, c12, c13, c14, c15, c16, c17, c18, c19, c20, c21, c22, c23, c24, c25) \
  {n ".speed", N " PWM SPEED", "SPEED", V, VcLever, false, 0, VuHz, .4f, White, c0, nullptr, .8f}, {n ".pwm", N " PWM", "PWM", V, VcLever, false, 0, VuPercent, 0, Green, c1, nullptr, .6f}, {n ".pw", N " PULSE WIDTH", "PW", V, VcLever, false, 0, VuPercent, 0, Green, c2, nullptr, .8f}, \
  {n ".sq", N " SQUARE", "~square", V, VcSwitch, true, 2, VuWords, at(2, 0), Black, c3, wOff, .6f}, {n ".saw", N " SAWTOOTH", "~saw", V, VcSwitch, true, 2, VuWords, at(2, 1), Black, c4, wOff, .6f}, {n ".noise", N " NOISE", "NOISE", V, VcLever, false, 0, VuPercent, 0, Grey, c5, nullptr, .5f}, \
  {n ".hpf", N " HPF", "HPF", F, VcLever, false, 0, VuHz, 0, Green, c6, nullptr, .6f}, {n ".hres", N " HPF RESONANCE", "RESH", F, VcLever, false, 0, VuPercent, 0, Red, c7, nullptr, .9f}, {n ".lpf", N " LPF", "LPF", F, VcLever, false, 0, VuHz, 1, Green, c8, nullptr, .6f}, {n ".lres", N " LPF RESONANCE", "RESL", F, VcLever, false, 0, VuPercent, 0, Red, c9, nullptr, .9f}, \
  {n ".il", N " FILTER INITIAL LEVEL", "IL", F, VcLever, false, 0, VuPercent, 0, Black, c10, nullptr, .9f}, {n ".al", N " FILTER ATTACK LEVEL", "AL", F, VcLever, false, 0, VuPercent, 0, Black, c11, nullptr, .9f}, {n ".fa", N " FILTER ATTACK", "A", F, VcLever, false, 0, VuSeconds, 0, Black, c12, nullptr, .8f}, {n ".fd", N " FILTER DECAY", "D", F, VcLever, false, 0, VuSeconds, 0, Black, c13, nullptr, .8f}, {n ".fr", N " FILTER RELEASE", "R", F, VcLever, false, 0, VuSeconds, 0, Yellow, c14, nullptr, .8f}, \
  {n ".vcf", N " VCF LEVEL", "VCF", A, VcLever, false, 0, VuPercent, 1, Grey, c15, nullptr, .3f}, {n ".sine", N " SINE", "~sine", A, VcLever, false, 0, VuPercent, 0, Grey, c16, nullptr, .7f}, {n ".a", N " ATTACK", "A", A, VcLever, false, 0, VuSeconds, 0, Black, c17, nullptr, .7f}, {n ".d", N " DECAY", "D", A, VcLever, false, 0, VuSeconds, 0, Black, c18, nullptr, .7f}, {n ".s", N " SUSTAIN", "S", A, VcLever, false, 0, VuPercent, 1, Black, c19, nullptr, .5f}, {n ".r", N " RELEASE", "R", A, VcLever, false, 0, VuSeconds, 0, Yellow, c20, nullptr, .7f}, {n ".level", N " LEVEL", "LEVEL", A, VcLever, false, 0, VuPercent, 1, Grey, c21, nullptr, .2f}, \
  {n ".ib", N " INITIAL BRILLIANCE", "BRILL", T, VcLever, false, 0, VuPercent, 0, Green, c22, nullptr, .7f}, {n ".iv", N " INITIAL LEVEL", "LEVEL", T, VcLever, false, 0, VuPercent, 0, Grey, c23, nullptr, .5f}, {n ".ab", N " AFTER BRILLIANCE", "BRILL", T, VcLever, false, 0, VuPercent, 0, Green, c24, nullptr, .7f}, {n ".av", N " AFTER LEVEL", "LEVEL", T, VcLever, false, 0, VuPercent, 0, Grey, c25, nullptr, .5f}

const VaultParam Table[] = {
  {"wah", "FOOT PEDAL", "PEDAL", SeLeft, VcSwitch, true, 2, VuWords, at(2, 0), Grey, 26, wPedal, 0},
  {"sustain", "SUSTAIN", "SUSTAIN", SeLeft, VcLever, false, 0, VuSeconds, 0, Yellow, 27, nullptr, .4f},
  {"porta", "PORTAMENTO", "PORTA", SeLeft, VcLever, false, 0, VuSeconds, 0, White, 5, nullptr, .3f},
  {"fsus", "SUSTAIN FOOT SWITCH", "SUST", SeLeft, VcSwitch, true, 2, VuWords, at(2, 0), Black, 28, wFoot, 0},
  {"fporta", "PORTAMENTO FOOT SWITCH", "PORTA", SeLeft, VcSwitch, true, 2, VuWords, at(2, 0), Black, 37, wFoot, 0},
  {"susmode", "SUSTAIN MODE", "I / II", SeLeft, VcSwitch, true, 2, VuWords, at(2, 0), Black, 30, wMode, .3f},
  {"gliss", "PORTAMENTO, GLISSANDO", "GLISS", SeLeft, VcSwitch, true, 2, VuWords, at(2, 0), Black, 29, wGlide, .3f},
  {"fxspeed", "TREMOLO, CHORUS SPEED", "SPEED", SeEffect, VcKnob, false, 0, VuHz, .5f, Black, 31, nullptr, .7f},
  {"fxdepth", "TREMOLO, CHORUS DEPTH", "DEPTH", SeEffect, VcKnob, false, 0, VuPercent, .6f, Black, 33, nullptr, .7f},
  {"tremolo", "TREMOLO", "TREM", SeEffect, VcSwitch, true, 2, VuWords, at(2, 0), Black, 34, wOff, .5f},
  {"chorus", "CHORUS", "CHORUS", SeEffect, VcSwitch, true, 2, VuWords, at(2, 1), Black, 35, wOff, .5f},
  {"fxon", "TREMOLO, CHORUS", "ON", SeEffect, VcSwitch, true, 2, VuWords, at(2, 0), Black, 36, wOff, .5f},
  ROW("1", "I", SeVco1, SeVcf1, SeVca1, SeTouch1, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 12, 13),
  ROW("2", "II", SeVco2, SeVcf2, SeVca2, SeTouch2, 14, 68, 69, 70, 71, 72, 73, 119, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92),
  {"pitch", "PITCH", "PITCH", SePitch, VcKnob, false, 0, VuSemis, .5f, Black, 93, nullptr, 0},
  {"fine", "FINE PITCH", "FINE", SePitch, VcKnob, false, 0, VuCents, .5f, Black, 94, nullptr, 0},
  {"detune", "DETUNE CH II", "DETUNE", SePitch, VcPaddle, true, 0, VuCents, .5f, White, 95, nullptr, .25f},
  {"ring.a", "RING ATTACK TIME", "ATTACK", SeRing, VcPaddle, true, 0, VuSeconds, 0, Black, 18, nullptr, .9f},
  {"ring.d", "RING DECAY TIME", "DECAY", SeRing, VcPaddle, true, 0, VuSeconds, 0, Black, 19, nullptr, .9f},
  {"ring.depth", "RING DEPTH", "DEPTH", SeRing, VcPaddle, true, 0, VuPercent, 0, Grey, 20, nullptr, .9f},
  {"ring.speed", "RING SPEED", "SPEED", SeRing, VcPaddle, true, 0, VuHz, 0, White, 21, nullptr, .9f},
  {"ring.mod", "RING MODULATION", "MOD", SeRing, VcPaddle, true, 0, VuPercent, 0, Grey, 22, nullptr, .8f},
  {"sub.wave", "SUB OSCILLATOR", "FUNC", SeSub, VcPaddle, true, 6, VuWords, at(6, 0), Black, 104, wSub, .3f},
  {"sub.speed", "SUB OSCILLATOR SPEED", "SPEED", SeSub, VcPaddle, true, 0, VuHz, .5f, White, 15, nullptr, .6f},
  {"sub.vco", "SUB OSCILLATOR TO VCO", "VCO", SeSub, VcPaddle, true, 0, VuPercent, 0, White, 16, nullptr, .4f},
  {"sub.vcf", "SUB OSCILLATOR TO VCF", "VCF", SeSub, VcPaddle, true, 0, VuPercent, 0, Green, 17, nullptr, .7f},
  {"sub.vca", "SUB OSCILLATOR TO VCA", "VCA", SeSub, VcPaddle, true, 0, VuPercent, 0, Grey, 108, nullptr, .7f},
  {"feet1", "I FEET", "I", SeFeet, VcLever, true, 6, VuWords, at(6, 1), White, 102, wFeet, .5f},
  {"feet2", "II FEET", "II", SeFeet, VcLever, true, 6, VuWords, at(6, 1), White, 103, wFeet, .5f},
  {"tone1", "I TONE", "I", SeTone, VcButton, true, Cs80Tones, VuWords, at(Cs80Tones, Cs80Panel), Yellow, 23, wTone1, .5f},
  {"tone2", "II TONE", "II", SeTone, VcButton, true, Cs80Tones, VuWords, at(Cs80Tones, Cs80Panel), Yellow, 24, wTone2, .5f},
  {"mix", "MIX", "MIX", SeMix, VcPaddle, true, 0, VuBipolar, .5f, Black, 8, nullptr, .5f},
  {"brilliance", "BRILLIANCE", "BRILL", SeMix, VcPaddle, true, 0, VuBipolar, .5f, Green, 109, nullptr, .3f},
  {"resonance", "RESONANCE", "RES", SeMix, VcPaddle, true, 0, VuPercent, 0, Red, 110, nullptr, .7f},
  {"t.pitch", "INITIAL PITCHBEND", "BEND", SeTouch, VcPaddle, true, 0, VuPercent, 0, White, 111, nullptr, .4f},
  {"t.speed", "AFTER TO SUB SPEED", "SPEED", SeTouch, VcPaddle, true, 0, VuPercent, 0, White, 112, nullptr, .7f},
  {"t.vco", "AFTER TO SUB VCO", "VCO", SeTouch, VcPaddle, true, 0, VuPercent, 0, White, 113, nullptr, .6f},
  {"t.vcf", "AFTER TO SUB VCF", "VCF", SeTouch, VcPaddle, true, 0, VuPercent, 0, Green, 114, nullptr, .7f},
  {"k.blow", "BRILLIANCE LOW", "LOW", SeKeys, VcPaddle, true, 0, VuBipolar, .5f, Green, 115, nullptr, .5f},
  {"k.bhigh", "BRILLIANCE HIGH", "HIGH", SeKeys, VcPaddle, true, 0, VuBipolar, .5f, Green, 116, nullptr, .5f},
  {"k.llow", "LEVEL LOW", "LOW", SeKeys, VcPaddle, true, 0, VuBipolar, .5f, Grey, 117, nullptr, .4f},
  {"k.lhigh", "LEVEL HIGH", "HIGH", SeKeys, VcPaddle, true, 0, VuBipolar, .5f, Grey, 118, nullptr, .4f},
  {"volume", "VOLUME", "VOLUME", SeKeys, VcKnob, false, 0, VuPercent, .8f, Black, 25, nullptr, 0},
};
static_assert(sizeof Table / sizeof *Table == Cs80Params && Cs80Params <= VaultParamsMax);
const VaultSection SectionTable[Sections] = {
  {"SUSTAIN, PORTAMENTO", CsWah, 7}, {"TREMOLO, CHORUS", CsEffectSpeed, 5},
  {"VCO I", CsRow1, 6}, {"VCF I", CsRow1 + CrHpf, 9}, {"VCA I", CsRow1 + CrVcf, 7}, {"TOUCH I", CsRow1 + CrInitBrill, 4},
  {"VCO II", CsRow2, 6}, {"VCF II", CsRow2 + CrHpf, 9}, {"VCA II", CsRow2 + CrVcf, 7}, {"TOUCH II", CsRow2 + CrInitBrill, 4},
  {"PITCH", CsPitch, 3}, {"RING MODULATOR", CsRingAttack, 5}, {"SUB OSCILLATOR", CsSubWave, 5}, {"FEET", CsFeet1, 2}, {"TONE SELECTOR", CsTone1, 2},
  {"MIX", CsMix, 3}, {"TOUCH RESPONSE", CsTouchPitch, 4}, {"KEYBOARD CONTROL", CsBrillLow, 5},
};

// ---- a row of the programmable panel written short: waves, pulse width, PWM speed and depth, noise; filters; their envelope;
// VCF LEVEL, sine; the amplitude's envelope; LEVEL; touch
enum : uint8_t { Off = 0, Sq = 1, Sw = 2, SqSw = 3 };
struct Ch { uint8_t wave; float pw, speed, pwm, noise; float f[4]; float e[5]; float vcf, sine; float a[4]; float level; float t[4]; };
void put(const Ch &c, float *v) {
  auto s = [&](int k, float x) { v[k] = x * .1f; }; s(CrSpeed, c.speed); s(CrPwm, c.pwm); s(CrPw, c.pw); v[CrSquare] = at(2, c.wave & 1); v[CrSaw] = at(2, c.wave >> 1 & 1); s(CrNoise, c.noise);
  for (int k = 0; k < 4; ++k) { s(CrHpf + k, c.f[k]); s(CrA + k, c.a[k]); s(CrInitBrill + k, c.t[k]); } for (int k = 0; k < 5; ++k) s(CrIl + k, c.e[k]); s(CrVcf, c.vcf); s(CrSine, c.sine); s(CrLevel, c.level);
}
constexpr Ch String1{Sw, 0, 0, 0, 0, {4, 8, 6, 8}, {7, 6, 6, 4, 2}, 10, 0, {6, 10, 6, 2}, 10, {5, 10, 0, 0}}, String3{Sw, 0, 0, 0, 0, {0, 0, 10, 0}, {0, 0, 0, 0, 0}, 10, 0, {8, 7, 10, 4}, 10, {0, 5, 0, 10}},
  Brass1{Sw, 0, 0, 0, 0, {0, 0, 4, 4}, {7, 7, 8, 7, 2}, 10, 0, {5, 10, 10, 2}, 10, {2, 10, 5, 7}}, Flute{Sw, 0, 0, 0, 0, {0, 0, 4, 10}, {0, 0, 0, 0, 0}, 10, 0, {6, 10, 10, 2}, 10, {2, 7.5f, 2, 10}},
  EPiano{Sq, 4, 0, 0, 0, {0, 0, 3, 2}, {6, 6, 0, 6, 2}, 10, 0, {0, 4, 4, 4}, 8, {3, 10, 0, 0}}, Clavi1{Sq, 7.7f, 0, 0, 0, {4, 6, 4, 4}, {4, 4, 0, 8, 2}, 10, 0, {0, 6, 4, 0}, 8, {2.5f, 10, 0, 0}},
  Harpsi1{Sq, 7, 0, 0, 0, {5, 2, 7, 2}, {0, 0, 0, 0, 0}, 10, 0, {0, 6, 2, 2}, 10, {0, 10, 0, 0}}, Organ1{Sw, 0, 0, 0, 0, {3, 10, 3, 10}, {0, 0, 0, 0, 0}, 10, 0, {0, 0, 10, 0}, 10, {0, 0, 0, 0}},
  Guitar1{Sq, 6.4f, 0, 0, 0, {4, 4, 5, 5}, {4, 4, 1, 4, 3}, 7, 0, {0, 5, 3, 3}, 10, {3, 10, 2, 10}}, Funky1{SqSw, 7, 5, 2, 0, {3, 10, 1.4f, 10}, {10, 8, 0, 2.4f, 4}, 10, 0, {1.6f, 3, 10, 0}, 10, {10, 10, 10, 10}},
  Funky3{Sq, 6, 7, 1.7f, 0, {4, 10, 2.4f, 10}, {10, 10, 10, 8, 3.6f}, 9, 8, {0, 5, 10, 2.5f}, 10, {10, 10, 5, 10}},
  String2{Sw, 0, 0, 0, 0, {4, 0, 10, 0}, {0, 0, 0, 0, 0}, 10, 0, {0, 10, 10, 2}, 10, {0, 1.7f, 0, 10}}, String4{Sw, 0, 0, 0, 0, {3, 0, 6, 0}, {4, 4, 4, 6, 2}, 10, 0, {4, 6, 10, 2}, 10, {2.3f, 0, 6, 10}},
  Brass2{Sw, 0, 0, 0, 0, {0, 0, 6, 2}, {8, 5, 8, 6, 3}, 10, 0, {7, 6, 8, 1}, 10, {3.5f, 0, 6, 10}}, Brass3{Sw, 0, 0, 0, 0, {0, 0, 4, 7}, {6, 7, 4, 4, 2}, 10, 0, {4, 6, 5, 2}, 10, {3, 6, 4, 10}},
  Bass{SqSw, 7, 0, 0, 0, {0, 9, 2, 9}, {3, 8, 0, 4, 2}, 10, 0, {2, 7, 0, 0}, 10, {8, 3, 0, 0}}, Clavi2{SqSw, 10, 0, 0, 0, {2, 0, 1, 2}, {0, 10, 0, 6, 4}, 6, 0, {0, 4, 3, 2}, 10, {4, 10, 0, 0}},
  Harpsi2{Sq, 7, 0, 0, 0, {6, 0, 7, 0}, {0, 0, 0, 0, 0}, 10, 0, {0, 6, 0, 0}, 10, {0, 0, 0, 0}}, Organ2{Sq, 0, 0, 0, 0, {0, 0, 4, 10}, {0, 0, 0, 0, 0}, 10, 0, {0, 3, 4, 0}, 10, {0, 0, 0, 0}},
  Guitar2{Sw, 2, 0, 0, 0, {2, 6, 3, 5}, {7, 8, 0, 7, 2}, 10, 0, {0, 6, 2, 2}, 10, {2, 10, 0, 10}}, Funky2{Sw, 0, 0, 0, 0, {4, 4, 5, 7}, {8, 8, 4, 4, 0}, 10, 0, {2, 5.6f, 4, 0}, 10, {4, 0, 0, 8}},
  Funky4{Sw, 0, 0, 0, 0, {4, 10, 4, 10}, {10, 10, 3, 3, 2}, 10, 10, {0, 6, 8, 0}, 10, {10, 10, 6, 10}};
const Ch *const Tones[2][Cs80Tones - 1] = {{&String1, &String3, &Brass1, &Flute, &EPiano, &Clavi1, &Harpsi1, &Organ1, &Guitar1, &Funky1, &Funky3}, {&String2, &String4, &Brass2, &Brass3, &Bass, &Clavi2, &Harpsi2, &Organ2, &Guitar2, &Funky2, &Funky4}};

// ---- what a recipe is heard with when PLAY is on: sixteenths, in C (the session's key takes them along)
enum : uint8_t { PhPad, PhSlow, PhStab, PhLine, PhKeys, PhArp, PhFunk, PhBass, PhSeq, PhHit, PhDrone, Phrases };
const VaultPhraseNote nPhPad[] = {{0,15,48,84,40},{0,15,55,84,40},{0,15,63,84,40},{0,15,67,84,40},{0,15,74,84,40},{16,15,44,80,50},{16,15,56,80,50},{16,15,60,80,50},{16,15,67,80,50},{16,15,72,80,50},{32,15,41,86,60},{32,15,53,86,60},{32,15,60,86,60},{32,15,68,86,60},{32,15,75,86,60},{48,15,43,82,40},{48,15,55,82,40},{48,15,62,82,40},{48,15,65,82,40},{48,15,70,82,40}};
const VaultPhraseNote nPhSlow[] = {{0,40,36,70,60},{0,40,55,70,60},{0,40,62,70,60},{0,40,67,70,60},{8,32,75,76,70},{24,24,79,82,80},{48,40,41,72,70},{48,40,56,72,70},{48,40,60,72,70},{48,40,67,72,70},{60,28,72,74,60},{96,30,43,70,70},{96,30,55,70,70},{96,30,60,70,70},{96,30,65,70,70},{112,14,74,78,90}};
const VaultPhraseNote nPhStab[] = {{0,3,48,104,0},{0,3,60,104,0},{0,3,63,104,0},{0,3,67,104,0},{6,2,48,92,0},{6,2,60,92,0},{6,2,63,92,0},{6,2,67,92,0},{12,4,50,108,0},{12,4,62,108,0},{12,4,65,108,0},{12,4,70,108,0},{22,2,51,96,0},{22,2,63,96,0},{22,2,67,96,0},{22,2,70,96,0},{28,4,53,110,0},{28,4,65,110,0},{28,4,68,110,0},{28,4,72,110,0},{32,3,48,104,0},{32,3,60,104,0},{32,3,63,104,0},{32,3,67,104,0},{38,2,46,92,0},{38,2,58,92,0},{38,2,62,92,0},{38,2,65,92,0},{44,12,44,112,80},{44,12,56,112,80},{44,12,60,112,80},{44,12,63,112,80},{44,12,67,112,80}};
const VaultPhraseNote nPhLine[] = {{0,8,67,80,40},{8,4,70,86,0},{12,12,72,98,90},{26,3,74,76,0},{29,3,75,82,0},{32,14,70,92,80},{48,6,67,84,30},{54,4,65,78,0},{58,4,63,82,0},{62,16,65,100,100},{80,12,60,84,70}};
const VaultPhraseNote nPhKeys[] = {{0,10,48,84,0},{0,9,63,72,0},{0,9,67,72,0},{0,9,70,72,0},{10,5,74,90,0},{16,9,44,80,0},{18,8,60,70,0},{18,8,63,70,0},{18,8,67,70,0},{28,3,72,94,0},{32,10,41,84,0},{32,8,56,74,0},{32,8,60,74,0},{32,8,63,74,0},{32,8,67,74,0},{43,2,75,88,0},{45,3,72,80,0},{48,12,43,82,0},{50,10,58,72,0},{50,10,62,72,0},{50,10,65,72,0},{50,10,69,72,0},{60,3,70,86,0}};
const VaultPhraseNote nPhArp[] = {{0,7,48,98,0},{2,3,60,79,0},{4,3,63,86,0},{6,3,67,73,0},{8,3,72,80,0},{10,3,67,87,0},{12,3,63,74,0},{14,3,60,81,0},{16,7,44,98,0},{18,3,56,75,0},{20,3,60,82,0},{22,3,63,89,0},{24,3,68,76,0},{26,3,63,83,0},{28,3,60,90,0},{30,3,56,77,0},{32,7,41,98,0},{34,3,53,91,0},{36,3,60,78,0},{38,3,65,85,0},{40,3,68,72,0},{42,3,65,79,0},{44,3,60,86,0},{46,3,56,73,0},{48,7,43,98,0},{50,3,55,87,0},{52,3,59,74,0},{54,3,65,81,0},{56,3,71,88,0},{58,3,65,75,0},{60,3,62,82,0},{62,3,59,89,0}};
const VaultPhraseNote nPhFunk[] = {{0,1,48,112,0},{3,1,60,84,0},{4,2,63,100,0},{4,2,67,100,0},{7,1,48,78,0},{10,1,58,96,0},{11,1,60,108,0},{14,1,55,86,0},{16,1,48,112,0},{19,1,60,80,0},{20,2,65,102,0},{20,2,70,102,0},{22,1,67,92,0},{26,1,51,98,0},{27,1,53,106,0},{29,1,54,90,0},{30,2,55,112,0}};
const VaultPhraseNote nPhBass[] = {{0,5,36,108,0},{6,1,36,80,0},{8,3,48,98,0},{12,3,46,92,0},{16,6,39,106,0},{24,3,43,96,0},{28,3,46,88,0},{32,5,41,108,0},{38,1,41,80,0},{40,3,53,98,0},{44,3,51,92,0},{48,8,43,110,60},{57,2,43,84,0},{60,3,35,100,0}};
const VaultPhraseNote nPhSeq[] = {{0,1,36,112,0},{1,1,48,76,0},{2,1,43,88,0},{3,1,51,70,0},{4,1,36,112,0},{5,1,67,76,0},{6,1,48,88,0},{7,1,46,70,0},{8,1,36,112,0},{9,1,48,76,0},{10,1,43,88,0},{11,1,51,70,0},{12,1,70,112,0},{13,1,55,76,0},{14,1,48,88,0},{15,1,46,70,0},{16,1,36,112,0},{17,1,48,76,0},{18,1,43,88,0},{19,1,51,70,0},{20,1,36,112,0},{21,1,67,76,0},{22,1,48,88,0},{23,1,46,70,0},{24,1,36,112,0},{25,1,48,76,0},{26,1,43,88,0},{27,1,51,70,0},{28,1,70,112,0},{29,1,55,76,0},{30,1,48,88,0},{31,1,46,70,0},{32,1,32,112,0},{33,1,44,76,0},{34,1,39,88,0},{35,1,47,70,0},{36,1,32,112,0},{37,1,63,76,0},{38,1,44,88,0},{39,1,42,70,0},{40,1,32,112,0},{41,1,44,76,0},{42,1,39,88,0},{43,1,47,70,0},{44,1,66,112,0},{45,1,51,76,0},{46,1,44,88,0},{47,1,42,70,0},{48,1,34,112,0},{49,1,46,76,0},{50,1,41,88,0},{51,1,49,70,0},{52,1,34,112,0},{53,1,65,76,0},{54,1,46,88,0},{55,1,44,70,0},{56,1,34,112,0},{57,1,46,76,0},{58,1,41,88,0},{59,1,49,70,0},{60,1,68,112,0},{61,1,53,76,0},{62,1,46,88,0},{63,1,44,70,0}};
const VaultPhraseNote nPhHit[] = {{0,10,60,108,0},{16,10,67,88,0},{28,10,55,96,0},{44,12,72,84,0},{44,12,63,84,0},{64,14,48,116,0},{80,10,70,80,0}};
const VaultPhraseNote nPhDrone[] = {{0,150,36,80,70},{0,150,43,80,70},{40,90,48,76,90},{72,70,55,72,60},{104,44,60,70,100}};
#define PH(n, l) {n, int(sizeof n / sizeof *n), l}
const VaultPhrase PhraseTable[Phrases] = {PH(nPhPad, 64), PH(nPhSlow, 128), PH(nPhStab, 64), PH(nPhLine, 96), PH(nPhKeys, 64), PH(nPhArp, 64), PH(nPhFunk, 32), PH(nPhBass, 64), PH(nPhSeq, 64), PH(nPhHit, 96), PH(nPhDrone, 160)};

#include "vault_cs80_recipes.inc"

bool same(const Ch &a, const Ch &b) { float x[Cs80Rows], y[Cs80Rows]; put(a, x); put(b, y); return std::equal(x, x + Cs80Rows, y); }
#include "vault_cs80_loudness.inc"
static_assert(sizeof Cs80Loudness == sizeof Recipes / sizeof *Recipes, "run tools/vault_loudness.py");
void read(int r, float *v) { const auto &q = Recipes[r]; v[CsVolume] = float(Cs80Loudness[r]) * .01f; put(q.one, v + CsRow1); put(q.two, v + CsRow2); for (int row = 0; row < 2; ++row) for (int t = 0; t < Cs80Panel; ++t) if (same(row ? q.two : q.one, *Tones[row][t])) v[row ? CsTone2 : CsTone1] = at(Cs80Tones, t); }
// A tone pressed: the row's levers go where the maker's own diagram has them, and from there they are yours (the first one
// moved puts PANEL back). On the instrument the levers stay and stand idle; what is heard is the same.
void moved(VaultPatch &p, int k) {
  if (k == CsTone1 || k == CsTone2) { const int row = k == CsTone2, t = vaultPlace(Table[k], p.v[size_t(k)]); if (t < Cs80Panel) put(*Tones[row][t], &p.v[size_t(row ? CsRow2 : CsRow1)]); }
  else if (k >= CsRow1 && k < CsPitch) p.v[size_t(k >= CsRow2 ? CsTone2 : CsTone1)] = at(Cs80Tones, Cs80Panel);
}
// A new tone out of several. A row is a voice, so it comes whole, and then its oscillator, its filter, its envelope or its touch may
// come from another; the second row from further away than the first. RING stays in the family: elsewhere it is out of place.
void cross(float *v, const VaultParents &p) {
  auto part = [&](int first, int count, const float *from, int at) { std::copy(from + at, from + at + count, v + first); };
  for (int row = 0; row < 2; ++row) {
    const int here = row ? CsRow2 : CsRow1; if (p.chance() < (row ? .75f : .5f)) { const bool near = p.chance() < (row ? .55f : .8f), other = p.chance() < .35f; const float *q = p.other(near); part(here, Cs80Rows, q, (row != 0) != other ? CsRow2 : CsRow1); if (p.chance() < .7f) v[row ? CsFeet2 : CsFeet1] = q[(row != 0) != other ? CsFeet2 : CsFeet1]; }
    static const struct { int at, count; float often, near; } parts[4] = {{0, 6, .4f, .4f}, {CrHpf, 9, .4f, .6f}, {CrA, 4, .3f, .85f}, {CrInitBrill, 4, .5f, .5f}};
    for (auto &q : parts) if (p.chance() < q.often) { const float *o = p.other(p.chance() < q.near); part(here + q.at, q.count, o, (p.chance() < .5f ? CsRow1 : CsRow2) + q.at); }
    v[row ? CsTone2 : CsTone1] = at(Cs80Tones, Cs80Panel);
  }
  // a voice has to have something to sound with
  for (int here : {int(CsRow1), int(CsRow2)}) if (v[here + CrSquare] < .5f && v[here + CrSaw] < .5f && v[here + CrNoise] < .15f && v[here + CrSine] < .2f) v[here + (p.chance() < .6f ? CrSaw : CrSquare)] = at(2, 1);
  static const struct { int at, count; float often, near; } rest[] = {{CsSustain, 2, .4f, .8f}, {CsEffectSpeed, 5, .55f, .4f}, {CsDetune, 1, .5f, .5f}, {CsRingAttack, 5, .5f, 1}, {CsSubWave, 5, .55f, .6f}, {CsMix, 1, .5f, .5f}, {CsBrilliance, 2, .4f, .6f}, {CsTouchPitch, 4, .5f, .6f}, {CsBrillLow, 4, .4f, .5f}};
  for (auto &q : rest) if (p.chance() < q.often) part(q.at, q.count, p.other(p.chance() < q.near), q.at);
}
bool idle(const float *v, int k) {   // what is behind a switch that is off, or a depth that is at nothing
  if (k >= CsRow1 && k < CsPitch) { const float *r = v + (k >= CsRow2 ? CsRow2 : CsRow1); const int q = (k - CsRow1) % Cs80Rows; if (q == CrPw || q == CrPwm) return r[CrSquare] < .5f; if (q == CrSpeed) return r[CrSquare] < .5f || r[CrPwm] < .04f; if (q == CrA || q == CrD || q == CrS || q == CrR) return false; if (q == CrAfterBrill || q == CrAfterLevel) return true; if (q == CrFa || q == CrFd || q == CrFr) return r[CrIl] < .04f && r[CrAl] < .04f; return false; }
  if (k == CsEffectSpeed || k == CsEffectDepth) return v[CsEffectOn] < .5f; if (k >= CsRingAttack && k <= CsRingSpeed) return v[CsRingMod] < .04f; if (k == CsSubSpeed) return v[CsSubVco] < .03f && v[CsSubVcf] < .03f && v[CsSubVca] < .03f;
  return k == CsTouchSpeed || k == CsTouchVco || k == CsTouchVcf || k == CsPorta;   // (they ask for a hand that leans, or a glide)
}
std::string seconds(float s) { char b[16]; if (s < .0995f) std::snprintf(b, sizeof b, "%.0f ms", double(s * 1000)); else std::snprintf(b, sizeof b, s < 1 ? "%.2f s" : "%.1f s", double(s)); return b; }
std::string hertz(float h) { char b[16]; if (h < 9.95f) std::snprintf(b, sizeof b, "%.1f Hz", double(h)); else if (h < 1000) std::snprintf(b, sizeof b, "%.0f Hz", double(h)); else std::snprintf(b, sizeof b, "%.1f kHz", double(h) / 1000); return b; }
std::string words(const VaultPatch &p, int k) {
  const float x = p.v[size_t(k)]; char b[24];
  if (k >= CsRow1 && k < CsPitch) switch ((k - CsRow1) % Cs80Rows) {
    case CrSpeed: return hertz(cs80PwmHz(x)); case CrPw: return std::to_string(int(std::lround(50 + 40 * x))) + "%"; case CrHpf: case CrLpf: return hertz(std::min(20000.f, 22.6f + Cs80FilterLow * std::exp2(cs80FilterOct(x))));
    case CrIl: std::snprintf(b, sizeof b, "-%.1f", double(x * 5)); return x > 0 ? b : "0"; case CrAl: std::snprintf(b, sizeof b, "+%.1f", double(x * 5)); return x > 0 ? b : "0";
    case CrFa: case CrA: return seconds(cs80Attack(x)); case CrFd: case CrFr: case CrD: case CrR: return seconds(cs80Decay(x));
    default: std::snprintf(b, sizeof b, "%.1f", double(x * 10)); return b;
  }
  switch (k) {
    case CsSustain: return x <= 0 ? "SHORT" : seconds(cs80Decay(x)); case CsPorta: return x <= 0 ? "SHORT" : seconds(cs80Glide(x)) + " / oct";
    case CsEffectSpeed: return vaultPlace(Table[CsTremolo], p.v[CsTremolo]) ? hertz(cs80TremoloHz(x)) : hertz(cs80ChorusHz(x));
    case CsPitch: case CsFine: case CsDetune: { const int c = cs80Cents(k, x); std::snprintf(b, sizeof b, "%s%d cents", c > 0 ? "+" : "", c); return b; }
    case CsRingAttack: return seconds(cs80Attack(x)); case CsRingDecay: return seconds(cs80Decay(x)); case CsRingSpeed: return hertz(cs80PwmHz(x)); case CsSubSpeed: return hertz(cs80SubHz(x));
    default: return "";
  }
}
void place(int k, float &x, float &y) {   // in the panel drawing's pixels; y: the row it is moved along
  static const float upper[] = {64, 210, 290, 400, 490}; y = 151;
  if (k < CsRow1) { static const uint8_t up[] = {1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0}, n[] = {0, 1, 2, 0, 1, 2, 3, 3, 4, 4, 5, 6}; x = up[k] ? upper[n[k]] : 64 + 72 * float(n[k]); if (!up[k]) y = 361; return; }
  if (k < CsPitch) { const int r = (k - CsRow1) % Cs80Rows; if (k >= CsRow2) y = 361; x = r < CrHpf ? 660 + 66 * float(r) : r < CrVcf ? 1090 + 66 * float(r - CrHpf) : r < CrInitBrill ? 1718 + 66 * float(r - CrVcf) : 2214 + 66 * float(r - CrInitBrill); return; }
  y = 595; static const float row[] = {72, 160, 242, 330, 390, 450, 510, 570, 664, 728, 788, 848, 908, 992, 1072, 1430, 1431, 1786, 1848, 1910, 1990, 2050, 2110, 2170, 2248, 2306, 2364, 2422};
  x = k < CsVolume ? row[k - CsPitch] : 2494;
}
} // namespace
const char *cs80ToneName(int row, int p) { return (row ? wTone2 : wTone1)[std::clamp(p, 0, Cs80Tones - 1)]; }
int cs80Cents(int param, float x) {   // a little still in the middle, as a centre detent
  float u = (x - .5f) * 2; const float a = std::fabs(u); u = a < .02f ? 0 : std::copysign((a - .02f) / .98f, u); return int(std::lround(param == CsPitch ? u * (u < 0 ? 500 : 700) : param == CsFine ? u * 30 : std::copysign(u * u, u) * 100));
}
const VaultPhrase &vaultPhrase(int machine, int recipe) { (void)machine; const int n = int(sizeof Recipes / sizeof *Recipes); return PhraseTable[Recipes[std::clamp(recipe, 0, n - 1)].phrase]; }
// What the SEQUENCER may move, how readily and how far (levers are laws already: a filter's tenth is nearly an octave). Feet go
// by octaves alone, since a footage of a fifth leaves the key; TONE sets a whole row and stays out of it.
static VaultSway sway(int p) {
  if (p >= CsRow1 && p < CsPitch) {
    static const VaultSway r[Cs80Rows] = {{.8f, .22f}, {1, .3f}, {1.5f, .28f}, {.25f, 1}, {.2f, 1}, {.8f, .22f}, {1.1f, .13f}, {.8f, .2f}, {3, .2f}, {1.5f, .3f}, {.7f, .2f}, {1.3f, .3f}, {.6f, .14f}, {1.2f, .22f}, {.4f, .18f}, {.4f, .2f}, {1, .3f}, {.4f, .1f}, {1, .22f}, {.7f, .28f}, {.7f, .16f}, {.5f, .18f}, {.7f, .3f}, {.5f, .25f}, {.5f, .3f}, {.4f, .25f}};
    return r[(p - CsRow1) % Cs80Rows];
  }
  switch (p) {
    case CsSustain: return {.5f, .2f}; case CsPorta: return {.6f, .3f}; case CsGliss: return {.1f, 1}; case CsEffectSpeed: return {.9f, .3f}; case CsEffectDepth: return {.9f, .3f}; case CsTremolo: case CsChorus: return {.15f, 1}; case CsEffectOn: return {.25f, 1};
    case CsDetune: return {.5f, .05f}; case CsRingAttack: case CsRingDecay: return {.5f, .3f}; case CsRingDepth: return {.8f, .3f}; case CsRingSpeed: return {1, .3f}; case CsRingMod: return {1.2f, .28f};
    case CsSubWave: return {.3f, 1, 0x1f}; case CsSubSpeed: return {1, .3f}; case CsSubVco: return {.4f, .04f}; case CsSubVcf: return {1.3f, .25f}; case CsSubVca: return {.8f, .22f}; case CsFeet1: case CsFeet2: return {.35f, 1, 0x2b};
    case CsMix: return {1.2f, .3f}; case CsBrilliance: return {2.4f, .28f}; case CsResonance: return {1.6f, .32f}; case CsTouchPitch: return {.3f, .1f}; case CsTouchSpeed: case CsTouchVcf: return {.5f, .25f}; case CsTouchVco: return {.3f, .06f};
    case CsBrillLow: case CsBrillHigh: return {.4f, .2f}; case CsLevelLow: case CsLevelHigh: return {.25f, .12f}; default: return {};
  }
}
static uint32_t scopes(int r) {   // by what the recipe is played with in its phrase
  auto b = [](std::initializer_list<int> l) { uint32_t m = 0; for (int k : l) m |= 1u << k; return m; };
  switch (Recipes[std::clamp(r, 0, int(sizeof Recipes / sizeof *Recipes) - 1)].phrase) {
    case PhPad: return b({VqChords, VqDrone, VqHands, VqLead}); case PhSlow: return b({VqDrone, VqChords}); case PhStab: return b({VqChords, VqPercussion, VqOstinato}); case PhLine: return b({VqLead, VqHands, VqOstinato}); case PhKeys: return b({VqHands, VqChords, VqArp, VqLead});
    case PhArp: return b({VqArp, VqOstinato, VqHands}); case PhFunk: return b({VqBass, VqOstinato, VqChords, VqPercussion}); case PhBass: return b({VqBass, VqOstinato}); case PhSeq: return b({VqOstinato, VqArp, VqBass, VqPercussion}); case PhHit: return b({VqPercussion, VqLead, VqOstinato}); default: return b({VqDrone});
  }
}
const VaultMachine &vaultCs80() {
  static const VaultMachine m = [] { static std::vector<VaultRecipe> r; for (auto &q : Recipes) r.push_back({q.name, q.family, q.rest, q.phrase}); VaultMachine k; k.name = "CS-80"; k.maker = "YAMAHA"; k.years = "1977"; k.voices = "8 VOICES"; k.param = Table; k.params = Cs80Params; k.section = SectionTable; k.sections = Sections; k.recipe = r.data(); k.recipes = int(r.size()); k.start = CsRow1 + CrLpf; k.read = read; k.moved = moved; k.place = place; k.text = words; k.sway = sway; k.scopes = scopes; k.cross = cross; k.idle = idle; return k; }();
  return m;
}
} // namespace amalthea
