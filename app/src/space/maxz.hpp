// MAXZ (module type 5): the recording AGC. Spec: spec/maxz.md.
// Original: init 10001fe34, reset 10001fef0, prepare 100020018, set-control 10002005c,
// param update 100020204/100020464, process 100020540; struct 0x5f8 bytes.
// Needs nothing from the engine besides the sample rate.
#pragma once
#include "limiter.hpp"

namespace sf {

struct Maxz {
    // Signal ports (orig +0x4c0):  in[0]=IN0 in[1]=IN1  fi[0]=FI0 fi[1]=FI1  out[0]=OUT0 out[1]=OUT1
    float in[2] = {0, 0}, fi[2] = {0, 0}, out[2] = {0, 0};

    // Control ports (orig +0x4d8 + 4*i), dirty flags orig +0x4a0 + i.
    enum {
        GAINATT, RETTHR, RETHOLD, FBFREQ, FBLEV, THRESHOLD, ATTACK, HOLD, RELEASE, MAXSPEED, MAXMODE,
        THRMIN, THRMAX, ATTMIN, ATTMAX, HOLDMIN, HOLDMAX, RELMIN, RELMAX, RMSLOW, RMSHIGH, RMSTIMES,
        RMSTIMEA, AMPLIMIT, LIMATTACK, LIMRELEASE, LIMHOLD, DLYSMPL, GDLYSMPL, FDLYSMPL, NCTL
    };
    // ctl[GAINATT], ctl[RETTHR], ctl[RETHOLD], ctl[DLYSMPL] are written by process() (outputs).
    float ctl[NCTL] = {};
    bool  dirty[NCTL] = {};

    void init(double rate);
    void reset();
    void prepare(double rate);
    void config(const char *name, float v);   // any port by name, "@" or not
    void setControl(int i, float v) { if (ctl[i] != v) { ctl[i] = v; dirty[i] = true; } }
    void process();
    ~Maxz();

    // ---- state (orig offsets) ----
    double sr = 0;            // +0x00
    float rmsLow = 0;         // +0x08  @RMSLOW as linear
    float rmsHigh = 0;        // +0x0c  @RMSHIGH as linear
    float powIn = 0;          // +0x10  smoothed input power (RMSTIMES)
    float powOut = 0;         // +0x14  smoothed gained power (RMSTIMEA)
    float gain = 1;           // +0x18  AGC gain
    float attLen = 0;         // +0x1c  attack, samples (float)
    float relLen = 0;         // +0x20  release, samples (float)
    float thr = 0;            // +0x24  threshold (linear rms)
    float coefS = 0;          // +0x28
    float coefA = 0;          // +0x2c
    float gainMax = 0;        // +0x30  @AMPLIMIT linear
    float modeRamp = 0;       // +0x34
    float modeTarget = 0;     // +0x38
    float modeStep = 0;       // +0x3c  10/sr
    float fbLevel = 0;        // +0x40
    float fbEnv = 0;          // +0x44
    double fbDly = 0;         // +0x48  current FI delay (s)
    double fbDlyTarget = 0;   // +0x50
    double fbFrac = 0;        // +0x58
    int speed = 0;            // +0x60
    int holdLen = 0;          // +0x64
    int holdCnt = 0;          // +0x68
    int thrHoldLen = 0;       // +0x6c
    int thrHoldCnt = 0;       // +0x70
    int fiWr = 0;             // +0x74
    int fiRd = 0;             // +0x78
    int fiLen = 0;            // +0x7c
    int fiMinOff = 0;         // +0x80  from @FDLYSMPL
    int attRingIdx = 0;       // +0x84
    int gDelay = 0;           // +0x88  from @GDLYSMPL
    bool above = false;       // +0x8c
    float *fiBufL = nullptr, *fiBufR = nullptr;  // +0x90/+0x98
    float attRing[256] = {};  // +0xa0
    PeakLimiter lim;          // +0x550

private:
    void update(int i);
    void updateTimes();
};

} // namespace sf
