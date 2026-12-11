// GAIN2 (module type 9; instance MAXZATT) - a stereo gain. Spec: spec/gain2.md.
// Original: init 10007348c, reset 1000734a4, prepare 1000734b4, set-control 1000734d8,
// process 100073504; struct 0x20 bytes. Needs nothing from the engine besides the sample rate.
//
// Port map (original offsets):
//   signal  IN0 -> in[0] [0x0c]   IN1 -> in[1] [0x10]   OUT0 -> out[0] [0x14]   OUT1 -> out[1] [0x18]
//   control 0 GAIN -> gain [0x1c], changed flag dirty [0x08] (set by setControl, never read)
#pragma once
#include <cstring>

namespace sf {

struct Gain2 {
    double sr = 0;            // [0x00]
    bool dirty = false;       // [0x08]
    float in[2] = {0, 0};     // [0x0c]
    float out[2] = {0, 0};    // [0x14]
    float gain = 0;           // [0x1c] GAIN

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);     // i = 0 (GAIN)
    void config(const char *name, float v);
    void process();
};

}  // namespace sf
