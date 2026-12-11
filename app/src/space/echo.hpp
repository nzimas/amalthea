// ECHO (module type 10; instances ECHO0..2) - tempo-synced stereo feedback delay.
// Reference implementation written from spec/echo.md. Compile with -ffp-contract=off.
//
// Port map (original struct offsets in brackets):
//   signal  IN0  -> in[0]  [0x58]     IN1  -> in[1]  [0x5c]
//           OUT0 -> out[0] [0x60]     OUT1 -> out[1] [0x64]
//   control 0 RATE     -> ctl[0] [0x68]  (0..1, quantised to 127 steps of @BEATSTEP)
//           1 FEEDB    -> ctl[1] [0x6c]  (feedback / echo level, read every sample)
//           2 @BEATMIN -> ctl[2] [0x70]  (0.015625)
//           3 @BEATSTEP-> ctl[3] [0x74]  (0.015625)
//           4 @BUFTIME -> ctl[4] [0x78]  (4.0 s)
//   changed flags flag[0..4] [0x50..0x54]
// Engine inputs passed explicitly: sample rate and tempo (bpm, double) at init(), the tempo setter
// setTempo() (the engine calls it on every bpm change), prepare() on rate change.
#pragma once
#include <cstdint>
#include <vector>

namespace sf {

struct Echo {
    double sr = 0;        // [0x00]
    double bpm = 0;       // [0x08]
    float frac = 0;       // [0x10] fractional part of the current delay (samples)
    float target = 0;     // [0x14] target delay, seconds
    float cur = 0;        // [0x18] current (gliding) delay, seconds
    float minT = 0;       // [0x1c] 5/sr
    float maxT = 0;       // [0x20] (N-5)/sr
    float fb[2] = {0, 0}; // [0x24] last wet sample per channel (also the feedback)
    int D = 0;            // [0x2c] integer delay
    int wr = 0;           // [0x30] write index
    int rd = 0;           // [0x34] read index
    int N = 0;            // [0x38] ring size
    std::vector<float> buf[2];  // [0x40], [0x48]
    uint8_t flag[5] = {0, 0, 0, 0, 0};
    float in[2] = {0, 0};
    float out[2] = {0, 0};
    float ctl[5] = {0, 0, 0, 0, 0};

    void init(double rate, double tempo);    // constructor + reset
    void config(const char *name, float v);  // "@BEATMIN", "@BEATSTEP", "@BUFTIME" (also "RATE", "FEEDB")
    void setControl(int idx, float v);       // engine's control write: store + mark changed if different
    void prepare(double rate);               // engine rate change (resets when different)
    void setTempo(double tempo);             // engine bpm change
    void reset();
    void process();                          // one sample

  private:
    float targetFromRate() const;
    void handle(int idx);
};

}  // namespace sf
