#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// The JD-990's controls and its choices (docs/JD-990.md). Table, draws, recipes: vault_jd990.cpp; its sound, Roland's own system on an interpreter
// with its sample player, filters and effects chips beneath: vault_jd990_core.*, played by vault_jd990_dsp.cpp; panel: vault_jd990_ui.cpp.
// Its system and its waves are files that the player brings (vault_rom.hpp).
// A control is one byte of a patch as the instrument numbers them (a wave and a delay's time are two), so many steps as it has there.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <array>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmJd990 = VmMore + 7;
const VaultMachine &vaultJd990();
std::unique_ptr<VaultEngine> vaultJd990Engine();
const VaultPhrase &vaultJd990Phrase(int recipe);
extern const VaultLook vaultJd990Look;
void jd990Rest();   // what was read of them is let go once nobody plays it (read again when next asked for)
bool jd990There();                                    // its four files are on the card
const std::vector<std::string> &jd990RecipeFaults();
constexpr int JdTones = 4, JdShape = 128, JdWaves = 195;
bool jd990Shape(int wave, std::array<float, JdShape> &);   // two turns of a wave, or its beginning if it has no turns, for the screen; false: there is none
// The sections, in the order of the table: PLAY, EFFECTS A and B, then eleven for each tone.
enum JdSection : int { JsPlay, JsEffectsA, JsEffectsB, JsWave, JsPitch, JsFilter, JsFilterEnv, JsLevel, JsLevelEnv, JsLfo1, JsLfo2, JsControl1, JsControl2, JsKeys, JdSections };
constexpr int JdWhole = JsWave, JdEach = JdSections - JdWhole;   // sections of the whole; of each tone
enum JdPlayControl : int { JpVolume, JpTrim, JpLevel, JpPan, JpFeel, JpLowFreq, JpLowGain, JpMidFreq, JpMidQ, JpMidGain, JpHighFreq, JpHighGain, JpPairAB, JpPairCD, JpGlide, JpGlideMode, JpGlideType, JpGlideTime, JpSolo, JpLegato, JpSync, JpSource1, JpSource2, JpPriority, JdPlayControls };
enum JdEffectsAControl : int { JaOrder, JaDist, JaPhaser, JaSpectrum, JaEnhancer, JaDistType, JaDrive, JaDistLevel, JaManual, JaRate, JaDepth, JaReso, JaPhaserMix, JaBand1, JaBand2, JaBand3, JaBand4, JaBand5, JaBand6, JaWidth, JaSens, JaEnhancerMix, JdEffectsAControls };
enum JdEffectsBControl : int { JbBalance, JbOrder, JbChorus, JbDelay, JbReverb, JbRate, JbDepth, JbChorusTime, JbChorusBack, JbChorusLevel, JbCentre, JbCentreLevel, JbLeft, JbLeftLevel, JbRight, JbRightLevel, JbBack, JbRoom, JbPredelay, JbEarly, JbDamp, JbTime, JbRoomLevel, JbSource1, JbDest1, JbAmount1, JbSource2, JbDest2, JbAmount2, JdEffectsBControls };
enum JdWaveControl : int { JwOn, JwWave, JwColour, JwFxm, JwSync, JwDelayMode, JwDelay, JwCoarse, JwFine, JwRandom, JwTrack, JwBend, JdWaveControls };
enum JdPitchControl : int { JiDepth, JiVelocity, JiVelTime, JiKeyTime, JiL0, JiT1, JiL1, JiT2, JiSustain, JiT3, JiL3, JdPitchControls };
enum JdFilterControl : int { JfMode, JfCutoff, JfReso, JfTrack, JfEnv, JdFilterControls };
enum JdFilterEnvControl : int { JeVelocity, JeVelTime, JeKeyTime, JeT1, JeL1, JeT2, JeL2, JeT3, JeSustain, JeT4, JeL4, JdFilterEnvControls, JdLevelEnvControls = JeL4 };   // (the level's ends at nothing)
enum JdLevelControl : int { JvLevel, JvBiasWay, JvBiasKey, JvBias, JvPan, JvPanTrack, JvCurve, JvHold, JdLevelControls };
enum JdLfoControl : int { JlShape, JlRate, JlDelay, JlFade, JlOffset, JlKey, JlPitch, JlFilter, JlLevel, JdLfoControls };
enum JdControlControl : int { JcDest1, JcDepth1, JcDest2, JcDepth2, JcDest3, JcDepth3, JcDest4, JcDepth4, JdControlControls };
enum JdKeysControl : int { JkLow, JkHigh, JkVelocity, JkPoint, JkFade, JdKeysControls };
constexpr int JdCounts[JdSections] = {JdPlayControls, JdEffectsAControls, JdEffectsBControls, JdWaveControls, JdPitchControls, JdFilterControls, JdFilterEnvControls, JdLevelControls, JdLevelEnvControls, JdLfoControls, JdLfoControls, JdControlControls, JdControlControls, JdKeysControls};
constexpr int jdFirst(int section) { int n = 0; for (int s = section < JdWhole ? 0 : int(JdWhole); s < section; ++s) n += JdCounts[s]; return n; }   // where a section begins: in the table, or in its tone
constexpr int JdHead = int(JdPlayControls) + int(JdEffectsAControls) + int(JdEffectsBControls);
constexpr int JdToneControls = jdFirst(JdSections);
constexpr int Jd990Params = JdHead + int(JdTones) * JdToneControls;
static_assert(Jd990Params <= VaultParamsMax);
constexpr int jdTone(int tone, int inIt) { return JdHead + tone * JdToneControls + inIt; }
constexpr int jdAt(int tone, int section, int control) { return section < JdWhole ? jdFirst(section) + control : jdTone(tone, jdFirst(section) + control); }
struct JdWhere { int tone, section, control; };       // (tone -1: the whole's)
constexpr JdWhere jdWhere(int k) { const int t = k < JdHead ? -1 : (k - JdHead) / JdToneControls; int i = k < JdHead ? k : (k - JdHead) % JdToneControls, s = k < JdHead ? int(JsEffectsB) : int(JsKeys); while (i < jdFirst(s)) --s; return {t, s, i - jdFirst(s)}; }
int jdLeast(int param);
int jdWhole(int param, float v);                      // the instrument's own number
float jdFrom(int param, int whole);
bool jdOn(const float *v, int tone);                  // it sounds
// A patch as the instrument's MIDI has it: 118 bytes for the whole, 92 for each tone.
constexpr int JdPatch = 486, JdCommon = 118, JdToneBytes = 92;
int jdByte(int param);                                // its place there (-1: none, or it is several's: see jdPatch); a wave's and a time's: the higher of two
void jdPatch(const float *v, float bpm, uint8_t *patch);
const uint8_t *jdOrder(int order);                    // group A: which effect stands in each of its four places (0 distortion, 1 phaser, 2 spectrum, 3 enhancer)
const uint8_t *jdOrderB(int order);                   // group B: 0 chorus, 1 delay, 2 reverb
const char *jdWaveName(int wave);
float jdSeconds(int time);                            // an envelope's time, 0 .. 100 (measured)
float jdTap(int time, float bpm);                     // a delay's time in milliseconds
int jdPress(int param);
int jdRow(int param, int d);
void jdPlace(int param, float &x, float &y);
} // namespace amalthea
