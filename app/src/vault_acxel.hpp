#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// Technos ACXEL (Quebec, 1987), VAULT's thirteenth machine (docs/ACXEL.md: what is known of it, what is inferred, what is ours).
// Cells, each an oscillator with a wave, a level and two envelopes, drawn on a grapher of 64 by 32 lights; or put together from a sample.
// Table, draws, recipes: vault_acxel.cpp; its sounds and the analysis: vault_acxel_sound.cpp; sound: vault_acxel_dsp.cpp; the Grapher: vault_acxel_ui.cpp.
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
constexpr int VmAcxel = VmMore + 8;
const VaultMachine &vaultAcxel();
std::unique_ptr<VaultEngine> vaultAcxelEngine();
const VaultPhrase &vaultAcxelPhrase(int recipe);
extern const VaultLook vaultAcxelLook;
bool acxelThere();
const std::vector<std::string> &acxelRecipeFaults();

constexpr int AxCells = 32, AxPoints = 32, AxZones = 4, AxBends = 2, AxShapes = 2;   // cells drawn, points a curve; the cells' volume curves from the lowest cells to the highest, their pitch curves; soft and hard
constexpr int AxMost = 128, AxFrames = 128, AxCard = 256, AxVoices = 16;             // cells a sound may have, its frames; cells on a card
constexpr int AxModels = 40, AxWaves = 32;                                          // sounds it has of its own; preset waves
enum : int {
  // SOUND: what the cells are made from
  AxSoundA, AxSoundB, AxMorph, AxSwap, AxCount, AxBreed, AxWay, AxFrom, AxRound, AxLength, AxGrid, AxCeiling,
  // CELLS: what is done to all of them
  AxSpectra, AxRange, AxStretch, AxTilt, AxStagger, AxWidth, AxTuning, AxPull, AxTune, AxConverter, AxCards, AxVoiceMost,
  // the spectra, a cell a column
  AxAmp, AxInt = AxAmp + AxCells, AxBeat = AxInt + AxCells, AxPhase = AxBeat + AxCells, AxWave = AxPhase + AxCells, AxDrawn = AxWave + AxCells,
  // CELL VOLUME, CELL PITCH: keys, then curves (zone by zone, soft then hard)
  AxCvTime = AxDrawn + AxPoints, AxCvHold, AxCvLoop, AxCv, AxCpTime = AxCv + AxZones * AxShapes * AxPoints, AxCpHold, AxCpLoop, AxCp,
  // the voice's envelopes, each its keys, then soft and hard
  AxVlTime = AxCp + AxBends * AxShapes * AxPoints, AxVlHold, AxVlLoop, AxRelease, AxVelocity, AxVelMode, AxVl,
  AxFlTime = AxVl + AxShapes * AxPoints, AxFlHold, AxFlLoop, AxFlDepth, AxKind, AxCut, AxRes, AxKeys, AxFl,
  AxFmTime = AxFl + AxShapes * AxPoints, AxFmHold, AxFmLoop, AxFmDelay, AxIndex, AxRatio, AxFm,
  AxCoTime = AxFm + AxShapes * AxPoints, AxCoHold, AxCoLoop, AxCoDepth, AxColour, AxCentre, AxNarrow, AxCo,
  // two LFOs: keys, a wave, an envelope
  AxLfo = AxCo + AxShapes * AxPoints, AxLfoKeys = 4, AxLfoSize = AxLfoKeys + 2 * AxPoints,
  // PLAY
  AxTouch = AxLfo + 2 * AxLfoSize, AxTouchTo, AxWheel, AxWheelTo, AxVolume, AcxelParams
};
enum : int { AlRate, AlDepth, AlTo, AlTime };   // an LFO's keys
static_assert(AcxelParams <= VaultParamsMax);
void axRest();                                                                       // nobody plays: its waves and sounds let go, once the last engine has let go too
enum AxDisplay : int { AdSound, AdCells, AdAmp, AdInt, AdBeat, AdPhase, AdWave, AdDrawn, AdCellVolume, AdCellPitch, AdVolume, AdFilter, AdFm, AdColour, AdLfo1, AdLfo2, AdPlay, AxDisplays };   // (a section of the table each)
enum AxSwapWay : int { SwSwap, SwSweep, SwDrift, SwGraft, AxSwaps };
enum AxWayOf : int { WyForward, WyBackward, WyPendulum, WyScramble, WyStill, AxWays };
enum AxSpectraKind : int { SkFas, SkDasI, SkDasP, AxSpectraKinds };
enum AxCeilingKind : int { CePile, CeMute, CeFold, AxCeilings };
enum AxTuningKind : int { TuDrawn, TuHarmonic, TuKey, AxTunings };
enum AxFilterKind : int { FkLow24, FkLow12, FkBand, FkHigh, FkOff, AxFilterKinds };
enum AxTarget : int { TgPitch, TgVolume, TgFilter, TgFm, TgColour, TgBeat, TgMorph, TgPlace, TgInt, TgTilt, AxTargets };
constexpr int AxOwnSound = AxModels + 1, AxSoundPlaces = AxModels + 2;                // SOUND A, B: the cells as drawn, the machine's own, the player's

struct AxCurve { int time, hold, loop, first; };                                     // where an envelope's controls are
constexpr AxCurve AxCurves[] = {{AxCvTime, AxCvHold, AxCvLoop, AxCv}, {AxCpTime, AxCpHold, AxCpLoop, AxCp}, {AxVlTime, AxVlHold, AxVlLoop, AxVl}, {AxFlTime, AxFlHold, AxFlLoop, AxFl}, {AxFmTime, AxFmHold, AxFmLoop, AxFm}, {AxCoTime, AxCoHold, AxCoLoop, AxCo}};
enum AxEnvelope : int { EnCells, EnPitch, EnVolume, EnFilter, EnFm, EnColour, AxEnvelopes };
constexpr int axLfo(int n, int k) { return AxLfo + n * AxLfoSize + k; }
int axKeysOf(int display, int &first);                                               // how many keys stand round a display, the first of them
int axRowOf(int param);                                                              // which drawn curve of its display a point is on (-1: a key)
int axRows(int display);
int axHome(int display);                                                               // the curve shown while the hand is on a key
int axColumnOf(int param);                                                           // and which of its 32 columns

// ---- the laws. INFERRED unless docs/ACXEL.md says otherwise
constexpr float AxTop = 13726.f;                                                     // Hz; measured: cells asked to go higher stay here
inline float axTime(float x) { return .04f * std::pow(1500.f, x); }                  // an envelope, end to end: 40 ms to 60 s
inline float axRelease(float x) { return .004f * std::pow(5000.f, x); }              // 4 ms to 20 s
inline float axLength(float x) { return std::exp2((x - .5f) * 8); }                  // times as long: a sixteenth to sixteen
inline float axCut(float x) { return 30 * std::exp2(9.4f * x); }                     // 30 Hz to 20 kHz
inline float axRate(float x) { return .02f * std::pow(1500.f, x); }                  // 0.02 to 30 Hz
inline float axBeat(float x) { const float b = 2 * x - 1; return b * b * b; }        // -1 .. 1 harmonic, finest round none
inline float axRange(float x) { return x * x * x; }                                  // DAS-P: up to one harmonic; DAS-I: x * 31 of them
inline float axIndex(float x) { return 12 * x * x; }
inline float axRatio(float x) { return std::round(x * 1600) * .01f; }                // 0 to 16 by hundredths
inline float axDelay(float x) { return x < .01f ? 0 : 4 * x * x; }
inline float axStretch(float x) { const float s = 2 * x - 1; return .6f * s * std::fabs(s); }   // harmonic n at n to the power of one and this
inline float axStagger(float x) { return 3 * x * x; }                                // seconds the last cell waits
inline float axSemis(float x) { return std::round((x - .5f) * 480) * .1f; }          // two octaves either way, by ten cents
inline float axCentre(float x) { return 1 + 31 * x; }

// ---- sounds (VaultSound, vault.hpp): cells by frames, each frame a level and a pitch from the sound's own note
inline float axLevel(uint8_t q) { return q ? std::pow(10.f, (float(q) - 255) * .0175f) : 0.f; }        // by .35 dB
inline uint8_t axLevelOf(float a) { return a < 3.5e-5f ? uint8_t(0) : uint8_t(std::clamp(int(std::lround(255 + std::log10(a) / .0175f)), 1, 255)); }
const char *axModelName(int model);
std::shared_ptr<const VaultSound> axModel(int model);                                // one of its own, made the first time (never on the audio thread)
struct AxTold { int cells = AxMost; float seconds = 0; };                            // (seconds 0: as long as it is, four and a fifth at most)
// A sample taken apart into cells: any thread but the audio's. Null: there is nothing to hear in it. note: what key plays it as it was
std::shared_ptr<const VaultSound> axTakeApart(const float *mono, size_t frames, float rate, const std::string &name, const AxTold &told = {});
} // namespace amalthea
