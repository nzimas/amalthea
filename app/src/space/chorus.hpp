// CHORUS (module type 12; instances CHOR0..2) - "Dimension D" style stereo chorus with 5 modes.
// Reference implementation written from spec/chorus.md. Compile with -ffp-contract=off.
//
// Port map (original struct offsets in brackets):
//   signal  IN0  -> in[0]  [0x2c]   IN1  -> in[1]  [0x30]
//           OUT0 -> out[0] [0x34]   OUT1 -> out[1] [0x38]
//   control 0 MODE -> ctl[0] [0x3c]  (mode = round(MODE*10), capped at 4: 0.0 dry, 0.1..0.4 modes 1..4)
//   changed flag flag[0] [0x28]
// Internals: a wavetable LFO [0x40, 0x868 bytes] and two DELAY units (type 11) [0x8a8], [0x8f0]
// with @BUFTIME 0.1 s. No engine inputs other than the sample rate.
#pragma once
#include <cstdint>

#include "xdelay_common.hpp"

namespace sf {

// Wavetable LFO used only by CHORUS. Two 256-point tables (+ guard point) selected by @WAVE0/@WAVE1,
// 32-bit phase accumulator, two outputs (second at a phase offset).
// Controls (index -> original offset inside the object):
//   0 FREQ [0x838] (exponent), 1 FREQATT [0x83c], 2 AMP [0x840], 3 MORPH [0x844], 4 PHASE deg [0x848],
//   5 OUT0 [0x84c] (output), 6 OUT1 [0x850] (output), 7 @FMIN Hz [0x854], 8 @FMAX Hz [0x858],
//   9 @WAVE0 [0x85c], 10 @WAVE1 [0x860]   (names are ours; the object has no port names)
// Waves: 0 sine, 1 triangle, 2 saw up, 3 square, 4 exponential rise/fall.
struct ChorusLfo {
    double sr = 0;
    float morph = 0, fmin = 0, fmax = 0, k = 1.0f;
    float tab[2][257];
    uint32_t inc = 0, phase = 0, offset = 0;
    uint8_t flag[11] = {0};
    float ctl[11] = {0};

    void init(double rate);
    void setControl(int i, float v);
    void reset();
    void prepare(double rate);
    void process();
    float out0() const { return ctl[5]; }

  private:
    void handle(int i);
    void freqFrom(float exponent);
    void makeWave(int wave, int t);
};

struct Chorus {
    double sr = 0;          // [0x00]
    int mode = 0;           // [0x08]
    float cX = 0;           // [0x0c] gain of the opposite channel's tap
    float cS = 0;           // [0x10] gain of the same channel's tap
    float dry = 1.0f;       // [0x14] dry gain (always 1)
    float wet = 0;          // [0x18] wet gain (= cX)
    float outGain = 0;      // [0x1c]
    float base = 0;         // [0x20] delay centre, fraction of the 0.1 s buffer
    float depth = 0;        // [0x24] modulation depth, same unit
    uint8_t flag[1] = {0};  // [0x28]
    float in[2] = {0, 0};
    float out[2] = {0, 0};
    float ctl[1] = {0};     // MODE
    ChorusLfo lfo;          // [0x40]
    xd::DelayUnit dl[2];    // [0x8a8] left, [0x8f0] right

    void init(double rate);
    void config(const char *name, float v);  // only "MODE"
    void setControl(int idx, float v);
    void prepare(double rate);
    void reset();
    void process();  // one sample

  private:
    void applyMode();
};

}  // namespace sf
