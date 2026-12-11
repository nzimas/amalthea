// PEQ2 (module type 2; instance PEQ = the reverb "EQ: nn" button) - one stereo peaking biquad
// (RBJ peaking EQ, double precision) with 4 fixed presets plus a parametric mode, followed by a
// per-preset output gain. Spec: spec/peq2.md.
// Original: init 100073518, reset 100073564, prepare 1000738d0, set-control 1000738e8,
// update 100073914, process 100073c74; struct 0x130 bytes. Needs only the sample rate.
//
// Port map (original offsets):
//   signal  IN0 -> in[0] [0xf8]  IN1 -> in[1] [0xfc]  OUT0 -> out[0] [0x100]  OUT1 -> out[1] [0x104]
//   control (ctl[i] at [0x108 + 4i], flag dirty[i] at [0xec + i]):
//     0 MGAIN  1 MFREQ  2 MQ  3 MODE  4 @MGMIN  5 @MGMAX  6 @MFMIN  7 @MFMAX  8 @MQMIN  9 @MQMAX
//   MODE: m = round(MODE*10) capped at 4; 0 = parametric (MGAIN/MFREQ/MQ), 1..4 = presets.
//
// libm: the original calls Apple's __exp10f, __sincosf_stret and log10f. On Apple platforms the same
// functions are used here; elsewhere correctly rounded substitutes (see spec: rare 1-ulp differences).
#pragma once

namespace sf {

struct Peq2 {
    enum { MGAIN, MFREQ, MQ, MODE, MGMIN, MGMAX, MFMIN, MFMAX, MQMIN, MQMAX, NCTL };
    double sr = 0;               // [0x00]
    double fmin = 1, fmax = 2;   // [0x08] [0x10]
    double kf = 1;               // [0x18] 1/log10(fmax/fmin)
    double freq = 1;             // [0x20]
    double A = 1;                // [0x28] 10^(dB/40)
    double Q = 1;                // [0x30]
    double outGain = 1;          // [0x38]
    double b0 = 0, b1 = 0, b2 = 0, a1 = 0, a2 = 0;   // [0x40..0x60]
    double zL[4] = {}, zR[4] = {};                   // [0x68] [0xa8]: x1, x2, y1, y2
    int mode = 0;                // [0xe8]
    bool dirty[NCTL] = {};       // [0xec]
    float in[2] = {}, out[2] = {};                   // [0xf8] [0x100]
    float ctl[NCTL] = {};        // [0x108]

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);
    void config(const char *name, float v);   // "MGAIN", "MODE", "@MFMIN", ...
    void process();

  private:
    void update(int i);
    void design(double f, double q, double a);   // coefficients only
    void fromGain();
    void fromFreq();
    void fromQ();
    void fromRange();
};

}  // namespace sf
