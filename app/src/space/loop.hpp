// LOOP (module type 3): the two-loop recorder with three pitched / Euclidean-gated playback taps.
// Spec: spec/loop.md.
// Original: init 100074be8, reset 100074da0, free 100074f50, prepare 100074fe0, set-tempo 100075074,
// set-transport 1000750d8, set-control 1000750ec, refresh-all 100075118, control update 10007530c,
// clear 100075ce8, start-transition 100075d90, import 100075ffc, snapshot 1000761b0,
// rec-start 1000762c0, rec-stop 100076384, read-sample 1000764d8, mix 1000769a8, tap 100076d50,
// direct envelope 100076efc, process 100077130; struct 0x8f0 bytes; six embedded 4th-order
// high-pass filters (FUN_100034738 family) at +0x4d0 + 0xb0*k.
//
// Engine inputs, all explicit here:
//   - sample rate and tempo at init; setTempo(bpm) (FUN_100015ec4), setPlaying(on) (FUN_100015ef8);
//   - `beat`: engine beat position (orig +0x10, written every sample before process(); only copied
//     into the module's own beat counter when the transport starts);
//   - importLoop(): the sampler's "load sample into loop" (orig +0x20/+0x90/+0xb8/+0xc0);
//   - requestSnapshot(): the sampler's "save loop" copy (orig +0x21/+0x22/+0x94/+0xc8/+0xd0,
//     engine FUN_100015f94). Neither affects the audio unless used.
// Nothing random.
//
// Signal ports (orig +0x404 + 4*i): 0 IN0 1 IN1 (recorded, from MAXZATT / IO noise)
//   2 CIN0 3 CIN1 (raw input, threshold detector) 4 TAP00 5 TAP10 6 TAP01 7 TAP11 8 TAP02 9 TAP12.
// Control ports (orig +0x42c + 4*i, changed flags +0x3dc + i):
//   0 LEN 1 FADE 2 TRANS 3 THRESHOLD 4 STEPS 5 STEPFADE 6-8 SPEEDTAP0..2 9-11 PULSETAP0..2 12 RESET
//   13 READY 14 MODE 15 RETREC 16 RETWAIT 17 RETGATE 18 RETTRANS 19-21 RETPTAP0..2
//   22-24 RETPULSE0..2 25 RETRECB 26 RETLIMATT 27 @LENMIN 28 @LENMAX 29 @FADEMAX 30 @TRANSMIN
//   31 @TRANSMAX 32 @THRMIN 33 @THRMAX 34 @THRHOLD 35 @STEPSMAX 36 @SPEEDMAX 37 @RMSTIMES
//   38 @LOWCUT 39 @BUFTIME.   RET* are written by the module.
#pragma once
#include <cstdint>
#include <vector>
#include <sys/mman.h>

namespace sf {

struct Loop {
    enum {
        LEN, FADE, TRANS, THRESHOLD, STEPS, STEPFADE, SPEEDTAP0, SPEEDTAP1, SPEEDTAP2, PULSETAP0,
        PULSETAP1, PULSETAP2, RESET, READY, MODE, RETREC, RETWAIT, RETGATE, RETTRANS, RETPTAP0,
        RETPTAP1, RETPTAP2, RETPULSE0, RETPULSE1, RETPULSE2, RETRECB, RETLIMATT, LENMIN, LENMAX,
        FADEMAX, TRANSMIN, TRANSMAX, THRMIN, THRMAX, THRHOLD, STEPSMAX, SPEEDMAX, RMSTIMES, LOWCUT,
        BUFTIME, NCTL
    };
    enum { IN0, IN1, CIN0, CIN1 };
    enum { TAP00, TAP10, TAP01, TAP11, TAP02, TAP12 };

    float in[4] = {};     // +0x404
    float out[6] = {};    // +0x414
    float ctl[NCTL] = {}; // +0x42c
    bool dirty[NCTL] = {};// +0x3dc

    double beat = 0;      // +0x10 engine beat clock (caller writes it before each process())

    void init(double rate, double bpm);
    void reset();
    void prepare(double rate);
    void setTempo(double bpm);
    void setPlaying(bool on);
    void setControl(int i, float v) { if (ctl[i] != v) { ctl[i] = v; dirty[i] = true; } }
    void config(const char *name, float v);
    void process();
    // Sampler hooks (optional). importLoop copies n frames; the swap happens at the next beat tick.
    void importLoop(const float *l, const float *r, int n);
    // Requests a copy of the playing loop into l/r (capacity >= bufSize); done in the next process();
    // snapshotDone() then returns the length (or -1 while pending / when none was requested).
    void requestSnapshot(float *l, float *r);
    int snapshotDone();

    // 4th-order high-pass (FUN_100034738 / 10003476c / 1000348d4 / 1000348ec / 100034918 / 100034ac0).
    struct Hpf4 {
        enum { FREQ, MIN, MAX };
        double sr = 0, fmin = 0, fmax = 0, k = 1;          // +0x00 +0x08 +0x10 +0x18
        double a1 = 0, a2 = 0, a3 = 0, a4 = 0, b0 = 0, b1 = 0, b2 = 0;  // +0x20..+0x50
        double x[4] = {}, y[4] = {};                       // +0x58, +0x78 ([0] most recent)
        bool dirty[3] = {};                                // +0x98
        float in = 0, out = 0;                             // +0x9c, +0xa0
        float ctl[3] = {};                                 // +0xa4 FREQ, MIN, MAX
        void init(double rate);
        void reset();
        void prepare(double rate) { if (sr != rate) { sr = rate; reset(); } }
        void set(int i, float v) { if (ctl[i] != v) { ctl[i] = v; dirty[i] = true; } }
        void update(int i);
        void coefs();
        void process();
    };

    // ---- state (orig offsets) ----
    double sr = 0, bpm = 0;          // +0x00 +0x08
    bool playing = false;            // +0x18
    bool recording = false;          // +0x19
    bool armed = false;              // +0x1a "ready"
    bool gate = false;               // +0x1b input above threshold (with hold)
    bool beatTick = false;           // +0x1c own beat counter crossed an integer this sample
    bool recBeatTick = false;        // +0x1d beats-since-record-start crossed an integer
    bool transActive = false;        // +0x1e loop-to-loop transition running
    bool direct = false;             // +0x1f MODE == Direct
    bool importPending = false;      // +0x20
    bool snapReq = false, snapReady = false;  // +0x21, +0x22
    double lenBeats = 0;             // +0x28
    double lastBeatInt = 0;          // +0x30
    double localBeat = 0;            // +0x38
    double recPhase = 0;             // +0x40 beats since start / last wrap
    double recBeatInt = 0;           // +0x48
    double recBeatPos = 0;           // +0x50
    double beatInc = 0;              // +0x58 beats per sample
    int readyVal = 0, resetVal = 0, mode = 0;  // +0x60 +0x64 +0x68
    int cur = 0, prev = 0;           // +0x6c recorded-into loop, +0x70 playing loop
    int fadeLen = 0;                 // +0x74 loop-end crossfade, samples
    int loopLen = 0;                 // +0x78 LEN in samples (<= bufSize)
    int bufSize = 0;                 // +0x7c
    int holdLen = 0, holdCnt = 0;    // +0x80 +0x84
    int steps = 1;                   // +0x88
    int lastLoopBeat = 0;            // +0x8c
    int importLen = 0, snapLen = 0;  // +0x90 +0x94
    float rms = 0, thr = 0, rmsCoef = 0;      // +0x98 +0x9c +0xa0
    float transInc = 0, transPos = 0;         // +0xa4 +0xa8
    float stepFade = 0, pulseInc = 0;         // +0xac +0xb0
    std::vector<float> impL, impR;            // +0xb8 +0xc0
    float *snapL = nullptr, *snapR = nullptr; // +0xc8 +0xd0
    bool patPending[3] = {};         // +0xd8
    int tapSteps[3] = {1, 1, 1};     // +0xdc
    int tapPulses[3] = {1, 1, 1};    // +0xe8
    int tapStep[3] = {};             // +0xf4
    float env[3] = {1, 1, 1};        // +0x100
    uint8_t pat[3][64] = {};         // +0x10c active Euclidean patterns
    uint8_t patNext[3][64] = {};     // +0x1cc pending patterns
    float speed[3] = {1, 1, 1};      // +0x28c
    bool rev[3] = {};                // +0x298
    bool full[2] = {};               // +0x29b loop has wrapped (length = loopLen)
    int wpos[2] = {};                // +0x2a0 write index (= length when not full)
    // The loops' memory (256 s each, as the plug-in's): zero pages, committed only as the loop writes them, so a unit
    // holds what its loop length uses, not 180 MB (SPACE, the Brick's 1 GB).
    struct LazyBuf {
        float *p = nullptr;
        size_t n = 0;
        LazyBuf() = default;
        LazyBuf(const LazyBuf &) = delete;
        LazyBuf &operator=(const LazyBuf &) = delete;
        LazyBuf &operator=(LazyBuf &&o) noexcept {
            if (this != &o) { release(); p = o.p; n = o.n; o.p = nullptr; o.n = 0; }
            return *this;
        }
        ~LazyBuf() { release(); }
        void release() { if (p) munmap(p, n * sizeof(float)); p = nullptr; n = 0; }
        void assign(size_t sz) {
            release();
            if (!sz) return;
            void *m = mmap(nullptr, sz * sizeof(float), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
            if (m == MAP_FAILED) return;
            p = static_cast<float *>(m);
            n = sz;
        }
        void zero() {   // all of it zero again, given back
            if (p) mmap(p, n * sizeof(float), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
        }
        size_t size() const { return n; }
        bool empty() const { return n == 0; }
        float &operator[](size_t i) { return p[i]; }
        const float &operator[](size_t i) const { return p[i]; }
        float *begin() { return p; }
    };
    LazyBuf bufL[2], bufR[2];  // +0x2a8.. +0x2b8..
    bool lrev[2][3] = {};            // +0x2c8 per loop/tap
    bool headFresh[2][3] = {};       // +0x2ce no loop-end crossfade on the first pass
    int ridx[2][3] = {};             // +0x2d4
    float lspeed[2][3] = {};         // +0x2ec
    float lfrac[2][3] = {};          // +0x304
    float hL[2][3][4] = {}, hR[2][3][4] = {};  // +0x31c, +0x37c
    Hpf4 hpf[6];                     // +0x4d0 ..

  private:
    void refreshAll();
    void update(int i);
    void makePattern(int t, int pulses);
    void speedUpdate(int t);
    void clearAll();
    void startTransition();
    void doImport();
    void doSnapshot();
    void tryStartRec();
    void tryStopRec();
    uint8_t patAt(int t, int i) const;
    float envelope(int t, float g);
    void readSample(int L, int t, int dir, int &idx, float &oL, float &oR);
    void tapPlay(int L, int t, float &oL, float &oR);
    float directGain(int t);
    void mix();
};

}  // namespace sf
