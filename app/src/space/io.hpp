// IO module (type 1) of SpaceFields: host input/output stage. Our own reconstruction from spec/io.md.
// Compile with -ffp-contract=off.
//
// Uses two shared helper classes of the original:
//   PeakLimiter (limiter.hpp, original 100083760..)   -- output limiter
//   SlotSwitch  (pflt.hpp, original 10001fb14..)       -- crossfading selectors (CHMOD, BYPASS)
//
// Port table (original offsets in the 0x2540-byte struct):
//   signals  (+0x20cc + 4*i): 0 INL  1 INR   -- the network's wet output coming back (alias OUTPUTL/R)
//                             2 OUTL 3 OUTR  -- the conditioned host input fed into the network (alias INPUTL/R)
//                             4 NOSL 5 NOSR  -- noise for LOOP:IN0/IN1 (alias NOISEL/R)
//                             6 DLYL 7 DLYR  -- OUTL/OUTR delayed by @DLYSMPL (dry for DWMIX)
//   controls (+0x20ec + 4*i, dirty flags at +0x20b8 + i):
//     0 INLEVL 1 INLEVR 2 OUTLEVL 3 OUTLEVR 4 CHMOD 5 BYPASS 6 SNOISE 7 DNOISE 8 WNOISE
//     9 @INAMP 10 @OUTAMP 11 @LIMATTACK 12 @LIMRELEASE 13 @LIMHOLD 14 @NOISEDB 15 @NOISEDYNDB
//     16 @NOISEBUFTIME 17 @DLYSMPL
//   host side: hostIn[2] (+0x08/+0x0c, written by the engine before the module vector runs),
//              hostOut[2] (+0x10/+0x14, read by the engine after the module vector).
//
// Extra inputs from the engine/caller:
//   - the noise sample bank (noise.m4a as the plug-in holds it: int16 frames, see makeNoiseTable)
//   - a random source returning arc4random()*2^-32 as float (original: arc4random, unseeded);
//     it is called once per noise channel every time that channel picks its sample (every reset).
#pragma once
#include <cstdint>
#include "limiter.hpp"
#include "pflt.hpp"   // SlotSwitch

namespace sf {

// One loaded noise sample (the original's sample object fields +0x28/+0x58/+0x60/+0x68).
struct NoiseSample {
    const int16_t *data = nullptr;  // frames as the plug-in stores them (trunc(float*32767))
    long frames = 0;                // 424305 for noise.m4a
    double duration = 0;            // frames / 44100.0
    double fileRate = 44100.0;      // the rate the sample was decoded to
};

// Converts the ALAC int16 frames (ir/noise.wav) to the plug-in's stored int16 values:
// ExtAudioFile gives float s/32768, the loader stores (short)(int)(f * 32767.0f).
void makeNoiseTable(const int16_t *alac16, long n, int16_t *out);

using RandFn = float (*)();
float defaultRand();  // arc4random()-based, like the original (NOT reproducible)

// Noise player with static/dynamic level (original helper 10000bf64.., 0xd8 bytes).
struct NoiseSrc {
    // params (+0xb0 + 4*i): 0 SNOISE 1 DNOISE 2 WNOISE 3 NOISEDB 4 NOISEDYNDB 5 floor dB (-80) 6 NOISEBUFTIME
    float par[7] = {};
    bool dirty[7] = {};
    bool statOn = false, dynOn = false;
    double sr = 0;
    float statGain = 0, dynGain = 0;
    int cur = -1;                      // selected sample index
    float inc = 0, incFrac = 0; int incInt = 0;
    const int16_t *data = nullptr; long len = 0; double dur = 0;
    long pos = 0; float frac = 0;
    float h[4] = {};                   // h[0] newest (+0x48) .. h[3] oldest (+0x54)
    float val = 0;                     // interpolated sample (+0x44)
    float *ebuf = nullptr; int elen = 0, eidx = 0; float esum = 0;
    int table[11] = {};                // noise sample indices (-1 = none)
    const NoiseSample *bank = nullptr; int nbank = 0;
    RandFn rnd = defaultRand;
    float in = 0, out = 0;             // +0xa8 follower input, +0xac output

    void init(double rate, const NoiseSample *b, int nb, RandFn r);
    void reset();
    void prepare(double rate) { if (sr != rate) { sr = rate; reset(); } }
    void set(int i, float v) { if (par[i] != v) { par[i] = v; dirty[i] = true; } }
    void update(int i);
    void advance();
    void process();
    ~NoiseSrc();
};

struct Io {
    double sr = 0;
    float hostIn[2] = {}, hostOut[2] = {};
    float a[2] = {}, b[2] = {};        // working pairs: input side (+0x08) / output side (+0x10)
    bool muteA = false, muteB = false; // +0x18 / +0x19 (engine mute requests)
    bool fading = false;               // +0x1a
    bool limOff = false;               // +0x1b (limiter bypass, never set in the paths we saw)
    float g = 1, wait = 0, gStep = 0, wStep = 0;
    float inGain[2] = {}, outGain[2] = {};
    int wr = 0, rd = 0;
    float dlyL[1024] = {}, dlyR[1024] = {};
    float sig[8] = {};                 // INL INR OUTL OUTR NOSL NOSR DLYL DLYR
    float ctl[18] = {};
    bool dirty[18] = {};
    SlotSwitch chmod, bypass;
    NoiseSrc noise[2];
    PeakLimiter lim;

    void init(double rate, const NoiseSample *bank, int nbank, RandFn r = defaultRand);
    void reset();
    void prepare(double rate);
    void set(int i, float v) { if (ctl[i] != v) { ctl[i] = v; dirty[i] = true; } }
    void config(const char *name, float v);   // by port name (with or without '@')
    void setMute(bool m) { if (muteB != m) { muteB = m; fading = true; } }
    void process();
private:
    void update(int i);
};

} // namespace sf
