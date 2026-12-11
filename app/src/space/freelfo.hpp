// FREELFO (module type 7; instance "LFO", modulates the reverb pre-delay rate). Spec: spec/freelfo.md.
// Original: init 10008477c, reset 1000847c8, free 1000847d0, prepare 1000847d8, set-control 1000847f4,
// refresh-all 100084820, control update 1000848cc, phase head 100084ae4, advance 100084c3c,
// process 100084db4; struct 0xd8 bytes.
//
// It is a wavetable oscillator that plays one of the "lfo <shape> [10].wav" files (one 10 Hz cycle of
// 4410 int16 frames at 44.1 kHz) with the 4-point "optimal 2x" interpolator. The caller passes the
// LFO tables in the engine's sample-bank load order: 0 sine, 1 triangle, 2 saw, 3 square.
//
// Port map (control ports at orig +0xac + 4*i, changed flags at +0xa0 + i; no signal ports):
//   0 RATE    -> ctl[RATE]     1 RATT -> ctl[RATT]      2 DEPTH -> ctl[DEPTH]   3 PHASE1 -> ctl[PHASE1]
//   4 OUT0    -> ctl[OUT0]     5 OUT1 -> ctl[OUT1]      6 WAVEFORM -> ctl[WAVEFORM]
//   7 @FREQMIN -> ctl[FREQMIN] 8 @FREQMAX -> ctl[FREQMAX]
// OUT0/OUT1 are written by process(). Only RATE, DEPTH, @FREQMIN, @FREQMAX and OUT0 are wired in
// the shipped algorithm (RATE = REVMRATE, DEPTH = REVMDEPTH, OUT0 -> PDELAY0/1:RATE0 x 0.04).
#pragma once
#include <cstdint>

namespace sf {

// One kind-0 entry of the engine's sample bank (orig entry +0x68 data, +0x60 frames, +0x28 rate, +0x30 freq).
struct LfoTable {
    const int16_t *data = nullptr;  // mono int16 frames
    long len = 0;                   // frames (4410 for the shipped files)
    double rate = 44100.0;          // table sample rate
    float baseFreq = 10.0f;         // frequency of one table pass ("[10]" in the file name)
};

struct FreeLfo {
    enum { RATE, RATT, DEPTH, PHASE1, OUT0, OUT1, WAVEFORM, FREQMIN, FREQMAX, NCTL };
    float ctl[NCTL] = {};       // +0xac
    bool dirty[NCTL] = {};      // +0xa0

    // init(): rate = engine sample rate, tables = LFO tables in bank order (see above), may be null.
    void init(double rate, const LfoTable *tables, int ntables);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v) { if (ctl[i] != v) { ctl[i] = v; dirty[i] = true; } }
    void config(const char *name, float v);   // "@FREQMIN", "RATE", ... (any port by name)
    void process();

    // ---- state (orig offsets) ----
    double sr = 0;              // +0x00
    int wave = 0;               // +0x08 bank slot in use
    float fmin = 0, fmax = 0;   // +0x0c, +0x10 copies of @FREQMIN / @FREQMAX
    float kinv = 1;             // +0x14 1/log10(fmax/fmin) or 1
    float baseFreq = 0;         // +0x18
    float ratio = 0;            // +0x1c table rate / sr
    long len = 0;               // +0x28
    const int16_t *data = nullptr;  // +0x30
    long pos[2] = {0, 0};       // +0x38 read index of head 0 / head 1
    float frac[2] = {0, 0};     // +0x48
    float hist[2][4] = {};      // +0x50 / +0x60, [0] newest; head 1 history is NOT cleared by init
    float incFrac = 0;          // +0x70
    int incInt = 0;             // +0x74
    int map[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1};  // +0x78 waveform -> table
    const LfoTable *tables = nullptr;  // +0xd0 (the bank)
    int ntables = 0;

  private:
    void refreshAll();
    void update(int i);
    void rateUpdate(float fminUsed);
    void setHead(int h);
    void advance(int h);
};

}  // namespace sf
