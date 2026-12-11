// HAAS (module type 15; instances HAAS0..2) - per-tap stereo placement: LR4 crossover, Haas delay on
// the far channel, far-side attenuation, output level, and an output-present detector.
// Reference implementation written from spec/haas.md. Compile with -ffp-contract=off.
//
// Port map (original struct offsets in brackets):
//   signal  IN0  -> in[0]  [0x4c]   IN1  -> in[1]  [0x50]
//           OUT0 -> out[0] [0x54]   OUT1 -> out[1] [0x58]
//   control 0 LEVEL      -> ctl[0] [0x5c]
//           1 PAN        -> ctl[1] [0x60]  (0 = left, 0.5 = centre, 1 = right)
//           2 RETOUTPRES -> ctl[2] [0x64]  (output written by the module: 1 = signal present)
//           3 @LDCOEF    -> ctl[3] [0x68]  (low-band delay coefficient; not configured -> 0)
//           4 @CFREQ     -> ctl[4] [0x6c]  (650 Hz)
//           5 @OUTAMP    -> ctl[5] [0x70]  (2.0)
//           6 @PANATT    -> ctl[6] [0x74]  (0.15)
//           7 @MAXDLY    -> ctl[7] [0x78]  (0.008 s)
//           8 @MODE      -> ctl[8] [0x7c]  (0.1 -> mode 1)
//   changed flags flag[0..8] [0x40..0x48]
// Internals: LR4 low-pass L/R [0x1a0]/[0x250], LR4 high-pass L/R [0x300]/[0x3b0],
//            DELAY units: low L [0x80], low R [0xc8], high L [0x110], high R [0x158].
// No engine inputs other than the sample rate.
#pragma once
#include <cstdint>
#include <vector>

#include "xdelay_common.hpp"

namespace sf {

struct Haas {
    double sr = 0;       // [0x00]
    int mode = 0;        // [0x08]
    int detN = 0;        // [0x0c] detector window (samples) = (int)(sr*0.01)
    int detIdx = 0;      // [0x10]
    float gain = 1.0f;   // [0x14]
    float panG[2] = {1.0f, 1.0f};  // [0x18] L, [0x1c] R
    float thr = 0;       // [0x20] detector threshold (mean |x|)
    float sum[2] = {0, 0};          // [0x24], [0x28]
    std::vector<float> det[2];      // [0x30], [0x38]
    uint8_t flag[9] = {0};
    float in[2] = {0, 0};
    float out[2] = {0, 0};
    float ctl[9] = {0};
    xd::DelayUnit dLowL, dLowR, dHighL, dHighR;
    xd::LR4 lpL, lpR, hpL, hpR;

    void init(double rate);
    void config(const char *name, float v);  // @LDCOEF @CFREQ @OUTAMP @PANATT @MAXDLY @MODE (and ports)
    void setControl(int idx, float v);
    void prepare(double rate);
    void reset();
    void process();  // one sample

  private:
    void handle(int idx);
    void updatePan();
    void updateGain();
    void setCutoff();
};

}  // namespace sf
