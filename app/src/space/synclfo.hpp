// SYNCLFO (module type 6; instances L00 L01 L10 L11 L20 L21 = the "Auto" generators). Spec: spec/synclfo.md.
// Original: init 1000488e4, reset 100048974, free 1000489bc, prepare 1000489c4, set-tempo 100048a1c,
// phase head 100048b48, set-transport 100048c80, set-control 100048d58, refresh-all 100048d84,
// control update 100048e60, advance 1000491dc, process 100049390; struct 0x150 bytes.
//
// Beat-synced wavetable LFO (sine table "lfo sine [10].wav", 4-point quadratic read) or a pulse
// counter that flips a ramped square, with random depth. Engine inputs, all explicit here:
//   - sample rate and tempo (bpm) at init; setTempo(bpm) when the host tempo changes
//     (engine FUN_10002596c -> FUN_10006ef28), setPlaying(on) on transport change (FUN_1000259e0);
//   - `beat`: the engine's beat position (double), written into the module before every process()
//     (orig +0x18, FUN_100015d48/FUN_10006ef84); only read when the phase is re-synced;
//   - the LFO tables (bank order: 0 sine, 1 triangle, 2 saw, 3 square);
//   - rand32: the random source. THE ORIGINAL CALLS arc4random() (unseeded, not reproducible); the
//     value is converted u32 -> float and scaled by 2^-32. Supply your own generator; the default
//     (null) uses a fixed xorshift32 so that runs are repeatable.
//
// Port map (control ports at orig +0x110 + 4*i, changed flags at +0x100 + i; no signal ports):
//   0 PULSE  1 MODE  2 RATE  3 RATE10  4 DEPTH  5 RAND  6 PHASE  7..11 OUT0..OUT4
//   12 (unnamed, +0x140) table select; no name maps to it, so it stays 0 = sine.
// OUT0..OUT4 are written by process(); only OUT[MODE % 5] is ever non-zero.
#pragma once
#include <cstdint>

#include "freelfo.hpp"  // LfoTable

namespace sf {

struct SyncLfo {
    enum { PULSE, MODE, RATE, RATE10, DEPTH, RAND, PHASE, OUT0, OUT1, OUT2, OUT3, OUT4, WAVE, NCTL };
    float ctl[NCTL] = {};       // +0x110
    bool dirty[NCTL] = {};      // +0x100

    double beat = 0;            // +0x18 engine beat clock, set by the caller before each process()

    void init(double rate, double bpm, const LfoTable *tables, int ntables);
    void reset();
    void prepare(double rate);
    void setTempo(double bpm);
    void setPlaying(bool on);
    void setControl(int i, float v) { if (ctl[i] != v) { ctl[i] = v; dirty[i] = true; } }
    void config(const char *name, float v);
    void process();

    uint32_t (*rand32)(void *ctx) = nullptr;  // see header comment
    void *randCtx = nullptr;

    // ---- state (orig offsets) ----
    bool playing = false;       // +0x00
    bool xfade = false;         // +0x01 head-1 -> head-0 crossfade running (after transport start)
    bool squareMode = false;    // +0x02 MODE >= 5: pulse counter
    bool toggle = false;        // +0x03 square direction
    double sr = 0;              // +0x08
    double bpm = 0;             // +0x10
    int divisor = 1;            // +0x20 rate in beats / pulse count
    float lastPulse = 0;        // +0x24
    float xfPos = 0;            // +0x28
    float xfInc = 0;            // +0x2c 10/sr
    float rampInc = 0;          // +0x30 20/sr
    float square = 1;           // +0x34
    int pulseCount = 0;         // +0x38
    int outIndex = 0;           // +0x3c
    int wave = 0;               // +0x40
    float randGain = 1;         // +0x44
    float prevY = 0;            // +0x48
    float baseFreq = 0;         // +0x4c
    float ratio = 0;            // +0x50
    long len = 0;               // +0x60
    const int16_t *data = nullptr;  // +0x68
    long refPos[2] = {0, 0};    // +0x70 phase reference (no PHASE offset)
    long readPos[2] = {0, 0};   // +0x80 read index (with PHASE offset)
    float refFrac[2] = {0, 0};  // +0x90
    float readFrac[2] = {0, 0}; // +0x98
    float hist[2][4] = {};      // +0xa0 / +0xb0, [0] newest
    float headOut[2] = {0, 0};  // +0xc0
    float incFrac[2] = {0, 0};  // +0xc8
    int incInt[2] = {0, 0};     // +0xd0
    int map[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1};  // +0xd8
    const LfoTable *tables = nullptr;  // +0x148
    int ntables = 0;
    uint32_t xs = 2463534242u;  // default generator state

  private:
    void refreshAll();
    void update(int i);
    void syncHead0();
    void head(int h);
    void advance(int h);
    float rnd01();
};

}  // namespace sf
