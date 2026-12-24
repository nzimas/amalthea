#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The K5000's controls and its choices (docs/K5000.md). Table, draws, recipes: vault_k5000.cpp; its sound: vault_k5000_core.hpp and its own
// program (vault_k5000_program.cpp), played by vault_k5000_dsp.cpp; panel: vault_k5000_ui.cpp.
// A control is a few bits of a patch as the instrument keeps it; its thousands of levels and rates are chosen whole, out of what its patches have
// (a library each for spectra, formants, envelopes and the rarely touched bytes), and shaped by zones on top.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmK5000 = VmMore + 3;
const VaultMachine &vaultK5000();
std::unique_ptr<VaultEngine> vaultK5000Engine();
const VaultPhrase &vaultK5000Phrase(int recipe);
extern const VaultLook vaultK5000Look;
bool k5000There();
const std::vector<std::string> &k5000RecipeFaults();
constexpr int KSources = 6;
// The sections, in the order of the table: PLAY, then seven for each source.
enum KSection : int { KsPlay, KsSource, KsHarmonics, KsFormant, KsFilter, KsAmp, KsLfo, KsHand, KsEach = KsHand, KSections = 1 + KsEach * KSources };
enum KPlayControl : int { KpVolume, KpCutoff, KpResonance, KpAttack, KpDecay, KpRelease, KpVelocity, KpLow, KpHigh, KpEvenOdd, KpBias, KpDepth, KpSpeed, KpKeys, KpAm, KpPorta, KpPortaTime, KpPatch, KpLevel, KPlayControls };
enum KSourceControl : int { KoOn, KoVolume, KoPan, KoPanType, KoCoarse, KoFine, KoFixed, KoDelay, KoLow, KoHigh, KoVeloType, KoVeloAt, KoPitch0, KoPitchT1, KoPitch1, KoPitchT2, KoTouch, KSourceControls };
enum KHarmonicsControl : int { KhSoft, KhLoud, KhEnvelope, KhZone, KhEvenOdd = KhZone + 7, KhAttack, KhDecay, KhRelease, KhGroup, KhMorph, KhGain, KhKeyGain, KhCurve, KhVelocity, KHarmonicsControls };
enum KFormantControl : int { KfBands, KfZone, KfBias = KfZone + 8, KfBy, KfDepth, KfT1, KfL1, KfT2, KfL2, KfT3, KfL3, KfT4, KfL4, KfLoop, KfVelocity, KfKey, KfShape, KfSpeed, KfSwing, KFormantControls };
enum KFilterControl : int { KcOn, KcMode, KcCutoff, KcReso, KcLevel, KcKey, KcVelocity, KcCurve, KcDepth, KcA, KcT1, KcL1, KcT2, KcL2, KcR, KcVelDepth, KFilterControls };
enum KAmpControl : int { KaA, KaT1, KaL1, KaT2, KaL2, KaR, KaKey, KaVelocity, KaCurve, KaVelAttack, KaVelRelease, KAmpControls };
enum KLfoControl : int { KLfoWave, KLfoSpeed, KLfoDelay, KLfoFade, KLfoSlower, KLfoVibrato, KLfoGrowl, KLfoTremolo, KLfoControls };
constexpr int KHandControls = 8;                      // the wheel's two (what, how far), then touch's
int k5At(int section, int control);                   // its place in the table
inline int k5Sec(int source, int section) { return section + source * KsEach; }   // (section: KsSource .. KsHand)
int k5Whole(int param, float v);                      // the instrument's own value
float k5From(int param, int whole);
struct K5Memory { uint8_t work[598], par[KSources][36], lib[KSources][5][2]; int8_t trim[KSources][19]; };   // 988 bytes. work: a patch's own first 82 and 86 a source; par: a source's 36 additive bytes; lib: which soft and loud spectrum, formant, envelopes, rare bytes; trim: seven zones, even-odd, three rates, eight of the formant
static_assert(sizeof(K5Memory) == 988);
const K5Memory &k5Start();
bool k5Write(K5Memory &, int param, int whole);       // false: not in its memory (VOLUME and the front's knobs)
int k5Read(const K5Memory &, int param);
void k5Kit(const K5Memory &, int source, uint8_t *kit806);   // the source's additive data as a patch has it
void k5Work(const K5Memory &, uint8_t *work598);             // and the rest
int k5ZoneOf(int harmonic);                           // 1 .. 64: which of the seven
struct K5Library { const uint8_t *data; int size, count; };
K5Library k5Library(int which);                       // 0 spectra, 1 formants, 2 envelopes, 3 rare bytes
bool k5On(const float *v, int source);
float k5Rise(const float *v);                         // seconds until a note is there
void k5Place(int param, float &x, float &y);
int k5Row(int param, int d);
int k5Press(int param);
} // namespace amalthea
