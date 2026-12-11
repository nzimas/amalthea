// SATUR (module type 13; instances SATUR0..2) - stereo table-driven saturator. Spec: spec/satur.md.
// Original: init 1000043ec, reset 10000445c, prepare 100004510, set-control 1000045b8,
// update 1000045e4, process 1000046f0; struct 0x30 bytes.
// Needs only the sample rate (stored, never used in the arithmetic) and the three curve
// tables, which are compiled in from satur_tables.inc (extract_satur_tables.py copies them
// out of the binary's __TEXT,__const).
//
// Port map (original offsets):
//   signal  IN0 -> in[0] [0x18]  IN1 -> in[1] [0x1c]  OUT0 -> out[0] [0x20]  OUT1 -> out[1] [0x24]
//   control 0 GAIN -> ctl[0] [0x28]   control 1 MODE -> ctl[1] [0x2c]
//   changed flags dirty[2] [0x14]
#pragma once
#include <cstdint>

namespace sf {
extern const float *gSaturCurves[3];   // set by the data loader: modes 0..2, 16385 floats each

struct Satur {
    double sr = 0;            // [0x00]
    float g = 0;              // [0x08] amount latched from GAIN
    float k = 1;              // [0x0c] input make-down factor 1 - c[mode]*g
    int mode = 0;             // [0x10] lroundf(MODE*10); tables exist for 0..2
    uint8_t dirty[2] = {};    // [0x14]
    float in[2] = {};         // [0x18]
    float out[2] = {};        // [0x20]
    float ctl[2] = {};        // [0x28] GAIN, MODE

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);
    void config(const char *name, float v);   // GAIN / MODE by name (no "@" params)
    void process();

    static float curve(int mode, int index);  // table value, index 0..16384
private:
    void update();
    void recomputeK();
};

}  // namespace sf
