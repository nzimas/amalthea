// SpaceFields PFLT (module type 16): a stereo multi-mode filter.
// Our own reconstruction from spec/pflt.md. Compile with -ffp-contract=off.
//
// Port table (original name -> member)
//   signal  IN0, IN1          -> in[0], in[1]
//   signal  OUT0, OUT1        -> out[0], out[1]
//   control 0 FREQ0           -> ctl[0]   (0..1, left channel)
//   control 1 FREQ1           -> ctl[1]   (0..1, right channel)
//   control 2 RES0            -> ctl[2]
//   control 3 RES1            -> ctl[3]
//   control 4 TYPE            -> ctl[4]   (slot = round(TYPE*10): 0 LP, 1 HP, 2 BP, 3 Notch,
//                                           4 LR4 lowpass, 5 LR4 highpass; 6..9 silent)
//   control 5 @FREQ0MIN       -> ctl[5]
//   control 6 @FREQ0MAX       -> ctl[6]
//   control 7 @FREQ1MIN       -> ctl[7]
//   control 8 @FREQ1MAX       -> ctl[8]
//   control 9 @POLE3          -> ctl[9]   (>0: the LP slot runs one biquad instead of two)
//   dirty flags               -> dirty[10]
//
// The engine passes the sample rate to init() and later to prepare(). The crossfade increment of
// the slot switcher is computed from the init() rate only (see spec).
#pragma once
#include <cstdint>

namespace sf {

// Fourth-order Linkwitz-Riley section (bilinear, tan prewarp), classes A (HP) and B (LP).
struct Lr4 {
    bool highpass = false;
    double sr = 0, fmin = 0, fmax = 0, span = 1.0;   // span = 1/log10(fmax/fmin) or 1
    double c[7] = {};                                 // a1..a4, b0(=b4), b1(=b3), b2
    double x[4] = {}, y[4] = {};
    float in = 0, out = 0;
    float p[3] = {};                                  // 0 freq (0..1), 1 min Hz, 2 max Hz
    uint8_t dirty[3] = {};

    void init(double rate, bool hp);
    void prepare(double rate);
    void set(int i, float v);
    void reset();
    void update(int i);
    void coeffs();
    void process();
};

// RBJ-style biquad, two identical stages in cascade (one for LP when POLE3 > 0).
// Classes C (LP), D (HP), E (BP, bandwidth in octaves), F (Notch).
struct Biquad2 {
    enum Kind { LP = 0, HP = 1, BP = 2, NOTCH = 3 };
    Kind kind = LP;
    double sr = 0;
    bool single = false;
    double fmin = 0, fmax = 0, span = 1.0;
    double q = 1.0;                                   // Q (LP/HP) or bandwidth in octaves (BP/Notch)
    double s1[4] = {}, s2[4] = {};                    // x1, x2, y1, y2 per stage
    double b0 = 0, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    float in = 0, out = 0;
    float p[5] = {};                                  // 0 freq, 1 res, 2 min, 3 max, 4 pole3
    uint8_t dirty[5] = {};

    void init(double rate, Kind k);
    void prepare(double rate);
    void set(int i, float v);
    void reset();
    void update(int i);
    void coeffs();
    void coeffsWork();
    void process();
};

// Crossfading slot switcher (10 slots), one-second linear crossfade.
struct SlotSwitch {
    bool active = false, startFlag = false;
    double sr = 0;
    float in[2] = {}, out[2] = {};
    float fade = 0, inc = 0;
    int cur = 0, next = -1, queued = -1;
    float sIn[2][10] = {}, sOut[2][10] = {};

    void init(double rate);
    void setFadeTime(float seconds);
    void prepare(double rate);
    void reset();
    void select(int slot);
    void process();
};

struct Pflt {
    double sr = 0;
    int type = 0;
    uint8_t dirty[10] = {};
    float in[2] = {}, out[2] = {};
    float ctl[10] = {};
    SlotSwitch sw;
    Lr4 lr4lp[2], lr4hp[2];                           // slots 4 and 5
    Biquad2 lp[2], hp[2], bp[2], notch[2];            // slots 0..3

    void init(double rate);
    void config(const char *name, float v);           // "@FREQ0MIN" etc., or any control name
    void setControl(int i, float v);
    void prepare(double rate);
    void reset();
    void process();

  private:
    void apply(int i);
    void resetSlot(int s);
    void runSlot(int s);
};

} // namespace sf
