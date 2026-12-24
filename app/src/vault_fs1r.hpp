#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The FS1R's controls and its choices (docs/FS1R.md). Table, draws, recipes: vault_fs1r.cpp; its sound: vault_fs1r_core.hpp, played by
// vault_fs1r_dsp.cpp; panel: vault_fs1r_ui.cpp. Its ninety formant sequences: assets/fs1r/sequences.bin.
// A control is a few bits of the instrument's own memory: of its voice (608 bytes), its part (52) or what its parts share (80).
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmFs1r = VmMore + 2;
const VaultMachine &vaultFs1r();
std::unique_ptr<VaultEngine> vaultFs1rEngine();
const VaultPhrase &vaultFs1rPhrase(int recipe);
extern const VaultLook vaultFs1rLook;
const std::vector<std::string> &fs1rRecipeFaults();
// The sections, in the order of the table: PLAY, the formant sequence, what the operators share, and the operators, a section each.
enum FsSection : int { FsPlay, FsSequence, FsAlgorithm, FsLfo, FsPitch, FsControl, FsFilter, FsVoiced, FsUnvoiced = FsVoiced + 8, FsSections = FsUnvoiced + 8 };
enum FsPlayControl : int { FpVolume, FpBalance, FpFormant, FpFm, FpAttack, FpDecay, FpRelease, FpTranspose, FpDetune, FpKeys, FpPriority, FpPorta, FpPortaTime, FpVelDepth, FpVelOffset, FpPan, FpPanKey, FpPanLfo, FpWheel, FpTouch = FpWheel + 4, FsPlayControls = FpTouch + 4 };
enum FsSeqControl : int { FqWhich, FqPlay, FqSpeed, FqStart, FqLoopA, FqLoopB, FqLoop, FqScratch, FqPitch, FqTrigger, FqDelay, FqVelSpeed, FqVelLevel, FqVoiced, FqUnvoiced = FqVoiced + 8, FsSeqControls = FqUnvoiced + 8 };
enum FsAlgControl : int { FaAlgorithm, FaFeedback, FaCorrect, FsAlgControls = FaCorrect + 8 };
enum FsLfoControl : int { FlWave1, FlSpeed1, FlDelay1, FlSync1, FlPitch, FlAmp, FlFreq, FlWave2, FlSpeed2, FlPhase2, FlSync2, FsLfoControls };
enum FsPitchControl : int { FgL0, FgT1, FgL1, FgT2, FgL2, FgT3, FgL3, FgT4, FgL4, FgVel, FgRange, FgScale, FsPitchControls };
constexpr int FsControlControls = 20;                 // FORMANT's five (what, how far), then FM's
enum FsFilterControl : int { FfOn, FfType, FfCutoff, FfReso, FfGain, FfKey, FfKeyPoint, FfDepth, FfL0, FfT1, FfL1, FfT2, FfL2, FfT3, FfL3, FfT4, FfAttackVel, FfScale, FfVelDepth, FfVelReso, FfLfo1, FfLfo2, FsFilterControls };
enum FsVoicedControl : int { VoLevel, VoForm, VoSkirt, VoWidth, VoFixed, VoCoarse, VoFine, VoTranspose, VoDetune, VoNoteScale, VoKeySync, VoHold, VoT1, VoL1, VoT2, VoL2, VoT3, VoL3, VoT4, VoL4, VoTimeScale, VoBreak, VoLeftCurve, VoLeft, VoRight, VoRightCurve, VoPitch0, VoPitchT1, VoPitch1, VoPitchT2, VoVelLevel, VoVelFreq, VoLfoAmp, VoLfoPitch, VoLfoFreq, VoBiasLevel, VoBiasFreq, VoBiasWidth, VoTrack, FsVoicedControls };
enum FsUnvoicedControl : int { UnLevel, UnMode, UnCoarse, UnFine, UnTranspose, UnNoteScale, UnWidth, UnSkirt, UnReso, UnHold, UnT1, UnL1, UnT2, UnL2, UnT3, UnL3, UnT4, UnL4, UnTimeScale, UnLevelKey, UnPitch0, UnPitchT1, UnPitch1, UnPitchT2, UnVelLevel, UnVelFreq, UnLfoAmp, UnLfoFreq, UnBiasLevel, UnBiasFreq, UnBiasWidth, FsUnvoicedControls };
int fs1rAt(int section, int control);                 // its place in the table
int fs1rWhole(int param, float v);                    // the instrument's own value
float fs1rFrom(int param, int whole);
struct FsMemory { uint8_t voice[608], part[52], common[80]; };
const FsMemory &fs1rStart();                          // a sound with nothing in it: what is no control stays so
bool fs1rWrite(FsMemory &, int param, int whole);     // false: not in its memory (VOLUME, SCRATCH)
int fs1rRead(const FsMemory &, int param);
bool fs1rFrequencyFixed(const float *v, int op);
double fs1rHertz(const float *v, int param);          // an operator's frequency as its controls stand: Hz where it is fixed, else times the note's
bool fs1rHeard(const float *v, bool voiced, int op);  // its level, its sequence or the voice's own controls bring it in
float fs1rRise(const float *v);                       // seconds until a note is there
bool fs1rThere();                                     // its sequences are whole
struct FsSequenceData { const uint8_t *head = nullptr; int frames = 0; };   // 32 bytes, then frames of fifty
FsSequenceData fs1rSequence(int which);               // 0 .. 89
void fs1rPlace(int param, float &x, float &y);
int fs1rRow(int param, int d);
int fs1rPress(int param);
} // namespace amalthea
