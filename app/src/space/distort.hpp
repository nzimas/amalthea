// DISTORT (module type 14; the input "Saturation" stage) - three chained stereo stages:
// soft saturation, sample-and-hold bit/rate reduction, and an overdrive shaper, each with its
// own wet amount. Spec: spec/distort.md.
// Original: init 10000c658, reset 10000c714, prepare 10000c80c, set-control 10000c924,
// update 10000c950, process 10000cac4; shapers 10000da4c / 10000da78; lerp 10000d8e4.
// struct 0x50 bytes. Needs only the sample rate.
//
// Port map (original offsets):
//   signal  IN0 -> in[0] [0x34]  IN1 -> in[1] [0x38]  OUT0 -> out[0] [0x3c]  OUT1 -> out[1] [0x40]
//   control 0 SATUR -> ctl[0] [0x44]   1 DECIM -> ctl[1] [0x48]   2 OVER -> ctl[2] [0x4c]
//   changed flags dirty[3] [0x30]
#pragma once
#include <cstdint>

namespace sf {

struct Distort {
    double sr = 0;           // [0x00]
    float satWet = 0;        // [0x08] SATUR<=0.05 ? SATUR*20 : 1
    float satur = 0;         // [0x0c] SATUR latched
    float levels = 0;        // [0x10] quantiser steps, round(exp2(12 - 11*DECIM))
    float phaseInc = 0;      // [0x14] hold-clock increment, (22050 - 19294*DECIM)/sr
    float phase = 0;         // [0x18]
    float decWet = 0;        // [0x1c] DECIM<=0.02 ? DECIM*50 : 1
    float held[2] = {};      // [0x20]
    float over = 0;          // [0x28] OVER latched
    float overWet = 0;       // [0x2c] OVER<=0.5 ? 2*OVER : 1
    uint8_t dirty[3] = {};   // [0x30]
    float in[2] = {};        // [0x34]
    float out[2] = {};       // [0x3c]
    float ctl[3] = {};       // [0x44] SATUR, DECIM, OVER

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);
    void config(const char *name, float v);   // SATUR / DECIM / OVER by name
    void process();

    static float lerp(float a, float lo, float hi);  // fmaf(hi - lo, a, lo)
    static float shapeSat(float u);                   // 10000da4c
    static float shapeOver(float u);                  // 10000da78
private:
    void update();
    void applySatur();
    void applyDecim();
    void applyOver();
    void clearState();
};

}  // namespace sf
