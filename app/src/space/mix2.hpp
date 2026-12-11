// MIX2 (module type 8; instances REVMIX and DWMIX) - two stereo inputs crossfaded by MIX with a
// selectable mix law (@CURVE) and an attenuator on the second pair. Spec: spec/mix2.md.
// Original: init 100083460, reset 1000834bc, prepare 100083504, set-control 100083568,
// update 100083594, process 1000836bc; struct 0x40 bytes. Needs only the sample rate.
//
// Port map (original offsets):
//   signal  IN00 -> in[0] [0x18]  IN01 -> in[1] [0x1c]  IN10 -> in[2] [0x20]  IN11 -> in[3] [0x24]
//           OUT0 -> out[0] [0x28] OUT1 -> out[1] [0x2c]
//   control 0 MIX -> ctl[0] [0x30]   1 ATTN1 -> ctl[1] [0x34]   2 @CURVE -> ctl[2] [0x38]
//           changed flags dirty[0..2] [0x14..0x16]
//   OUT0 = IN00*(1-w) + IN01*(1-ATTN1)*w,  OUT1 = IN10*(1-w) + IN11*(1-ATTN1)*w,  w = law(MIX)
#pragma once

namespace sf {

struct Mix2 {
    enum { MIX, ATTN1, CURVE, NCTL };
    double sr = 0;            // [0x00]
    float w = 0;              // [0x08] mix weight after the law
    float g1 = 0;             // [0x0c] 1 - ATTN1
    int law = 0;              // [0x10] round(@CURVE*10): 0 linear, 1 log, 2 hyperbolic, other = frozen
    bool dirty[NCTL] = {};    // [0x14]
    float in[4] = {};         // [0x18]
    float out[2] = {};        // [0x28]
    float ctl[NCTL] = {};     // [0x30]

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);
    void config(const char *name, float v);   // "MIX", "ATTN1", "@CURVE"
    void process();

  private:
    void update(int i);
    void lawAndFlags();
};

}  // namespace sf
