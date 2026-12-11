// DELAY (module type 11; instances PDELAY0, PDELAY1 = the reverb pre-delays, also used inside CHORUS)
// - one modulated tap read with a 4-point "optimal" polynomial interpolator. Spec: spec/delay.md.
// Original: init 100004000, reset 100004020, free 100004154, prepare 10000417c, set-control 100004194,
// update 1000041c0, process 100004304, interpolator 10000db00; struct 0x48 bytes.
// Needs only the sample rate.
//
// Port map (original offsets):
//   signal  IN -> in [0x2c]   TAP0 -> tap0 [0x30]
//   control 0 RATE0 -> ctl[0] [0x34]  (fraction of @BUFTIME; summed engine input, e.g. 0.8 + 0.04*LFO)
//           1 ATT0  -> ctl[1] [0x38]  (tap gain = 1 - ATT0)
//           2 RATT0 -> ctl[2] [0x3c]  (delay *= 1 - RATT0)
//           3 @BUFTIME -> ctl[3] [0x40] (seconds)
//           changed flags dirty[0..3] [0x28..0x2b]
#pragma once
#include <vector>

namespace sf {

struct Delay {
    enum { RATE0, ATT0, RATT0, BUFTIME, NCTL };
    double sr = 0;          // [0x00]
    float maxT = 0;         // [0x08] (N-5)/sr seconds
    float frac = 0;         // [0x0c]
    float gain = 0;         // [0x10] 1 - ATT0
    int rd = 0;             // [0x14] read index
    int wr = 0;             // [0x18] write index
    int N = 0;              // [0x1c] buffer length
    std::vector<float> buf; // [0x20]
    bool dirty[NCTL] = {};  // [0x28]
    float in = 0;           // [0x2c] IN
    float tap0 = 0;         // [0x30] TAP0
    float ctl[NCTL] = {};   // [0x34]

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);
    void config(const char *name, float v);   // "RATE0", "ATT0", "RATT0", "@BUFTIME"
    void process();

    static float interp(float n, float p0, float p1, float p2, float frac);  // 10000db00

  private:
    void update(int i);
    void setDelay();
    void resize();
};

}  // namespace sf
