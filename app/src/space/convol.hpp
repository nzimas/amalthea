// CONVOL (module type 4; instance CONVOL) - the convolution reverb: a stereo IR (2 paths: IN0*IR_L ->
// OUT0, IN1*IR_R -> OUT1), preprocessed by LEN / FADE / PITCH / RAMP ("Amplify") / REVERSE on a
// background "IR library" thread, convolved by a three-level partitioned FFT convolution (7x64, 7x512,
// up to 200x4096) with 64 samples latency and a fixed gain of 0.0632, and swapped in through a
// 0.1 s fade-out / 0.1 s fade-in. Spec: spec/convol.md.
//
// Original: init 10006f134, reset 10006f3d8, free 10006f574, prepare 10006fcb4, set-control 10006fccc,
// per-port update 10006ffa4, process 100071e3c, convolution core 100070144, state clear 10006fd08,
// bank build (callback) 10006f650/10006f67c; IR library 100033948..1000344dc and IR object
// 100010668..100010e10 (preprocessing 100010880, pitch interpolator 10000db84); loader
// AURAppIrLib loadIr:irList:irFilesPath:irLength:ir0:ir1: (10001c88c). Struct 0x25d3e90 bytes.
//
// Port map (original offsets; S = struct):
//   signal  IN0 -> in[0] [S+0xcb4470]  IN1 -> in[1] [+0xcb4474]  OUT0 -> out[0] [+0xcb4478]
//           OUT1 -> out[1] [+0xcb447c]
//   control ctl[i] at [S+0xcb4480 + 4i], changed flags dirty[i] at [S+0xcb4464 + i]:
//     0 LEN  1 FADE  2 PITCH  3 RAMP  4 REVERSE  5 RETLEN (output: IR seconds * 0.01)
//     6 @PITCHMIN  7 @PITCHMAX  8 @RAMPMIN  9 @RAMPMAX
//
// Engine inputs: the IR source (setIr: what the main thread hands to the library after reading
// irs0/irs1.m4a, see loadLibraryIr) and the timing of the asynchronous IR rebuild (workerDelay /
// runWorker): in the original that moment depends on thread scheduling, which is the reason two
// renders can differ. Everything else is deterministic.
//
// Exactness: the IR preprocessing (length, pitch resampling, Amplify ramp, fade, reverse) is
// bit-exact, including Apple's vDSP_vrampmul arithmetic (modelled, verified against libvDSP on
// macOS 27.2.1 / M5). The FFTs are our own (double precision internally, results rounded to float);
// the original uses vDSP_fft_zript, whose rounding cannot be reproduced, so the wet output agrees to
// within float rounding, not bit for bit. Partitioning, MAC order and fusing, scaling, latency and
// scheduling (including which tail partitions the original never computes) are the original's.
#pragma once
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <cstdint>
#include <thread>
#include <vector>

namespace sf {

// ---- IR library side -------------------------------------------------------------------------

// One library IR, decoded the way the original's loader does it: frames [start, start+len) of
// irs0/irs1 (stereo, 44.1 kHz) as float, len capped at 793800 (18 s), optional gain when the list's
// "normalised" flag is 0 (all factory IRs have flag 1 = no gain). `pcm` = interleaved int32 stereo
// (ir/irs0.wav, ir/irs1.wav: 24-bit ALAC in the top bits), converted as int32 * 2^-31 (exact; checked
// against ExtAudioFile on this Mac).
void loadLibraryIr(const int32_t *pcm, long totalFrames, long start, long len, bool normalisedFlag,
                   double gain, std::vector<float> &L, std::vector<float> &R);

// The derived IR's parameters as the library holds them (IR object +0x90.. +0x9c, +0x20).
struct IrParams {
    float cut = 0;      // +0x90  = (float)((double)LEN * 0.99)
    float pitch = 0;    // +0x94  (<= 0 is replaced by 1)
    float ramp = 0;     // +0x98  "Amplify": |ramp| > 1 ramps the IR (1 -> ramp, or |ramp| -> 1)
    float fade = 0;     // +0x9c  fraction of the IR faded out at the end (0 = off)
    int reverse = 0;    // +0x20  1 = reversed
};

// Preprocessing of 100010880. Output buffers have P samples (n used + zero padding),
// P = max(0x2fc0, 0xfc0 + 4096*ceil((n-0xfc0)/4096)). Returns false when the source is empty
// (the original then installs nothing but still requests a swap).
struct ProcessedIr {
    std::vector<float> L, R;
    int n = 0;        // samples of IR
    int P = 0;        // padded length
    double secs = 0;  // (double)(float)n / 44100
};
bool preprocessIr(const std::vector<float> &srcL, const std::vector<float> &srcR, double srcRate,
                  IrParams &p, ProcessedIr &out);

// Bit-exact model of vDSP_vrampmul(p,1,&start,&step,p,1,N) in place; `align` = (address/4) % 4 of p.
void vrampmulApple(float *p, int align, float &start, float step, long N);

// ---- the module --------------------------------------------------------------------------------

// The floating point mode (aarch64 FPCR: flush-to-zero) of the calling thread; a helper thread takes its owner's, so its
// part of the sound is the same whichever thread does it.
inline uint64_t fpcrGet() {
#if defined(__aarch64__)
    uint64_t v; asm volatile("mrs %0, fpcr" : "=r"(v)); return v;
#else
    return 0;
#endif
}
inline void fpcrSet(uint64_t v) {
#if defined(__aarch64__)
    asm volatile("msr fpcr, %0" ::"r"(v));
#else
    (void)v;
#endif
}

struct Convol {
    enum { LEN, FADE, PITCH, RAMP, REVERSE, RETLEN, PITCHMIN, PITCHMAX, RAMPMIN, RAMPMAX, NCTL };
    static const int SB = 64, MB = 512, LB = 4096;   // partition sizes (FFT sizes 128, 1024, 8192)
    static const int SN = 7, MN = 7, LMAX = 200;     // partitions per level (large: up to 200)

    // One prepared IR (the original keeps two, at S+0xcb44a8 and S+0x1944190, and swaps pointers).
    struct Bank {
        bool ready = false;   // +0
        int spacing = 0;      // +4  4096 / numLarge: samples between two large-partition MACs
        int numLarge = 0;     // +8
        float secs = 0;       // +0xc
        // partition spectra, vDSP packed layout [re(B) | im(B)] (im[0] = Nyquist), imaginary parts
        // k >= 1 negated (the original stores conjugates); [channel][partition*2B + ...]
        std::vector<float> s[2], m[2], l[2];
    };

    // ---- ports ----
    float in[2] = {}, out[2] = {};
    bool stub = false;   // SPACE's units: ports only (the shared reverb does the work)
    float ctl[NCTL] = {};
    bool dirty[NCTL] = {};

    // ---- module state (original offsets) ----
    double sr = 0;          // +0x00
    bool fadingIn = false;  // +0x08
    bool fadingOut = false; // +0x09
    bool hasSlot = true;    // +0x10 != -1 (the library has the derived IR entry; false = pass-through)
    float g = 1;            // +0x5c crossfade gain
    float gStep = 0;        // +0x60 (float)(10/sr)
    Bank bank[2];
    int active = 0;         // +0x25d3e78 / +0x25d3e80

    // convolution state (+0x14 .. +0x58 and the buffers cleared by 10006fd08)
    int iS = 0, iM = 0, iL = 0;    // FDL write positions (+0x14, +0x18, +0x1c)
    int oS = 0, oM = 0, oL = 0;    // output read positions (+0x20, +0x24, +0x28)
    int pS = 0, pM = 0, pL = 0;    // FDL slot for the next spread MAC (+0x2c, +0x30, +0x34)
    int cS = 0, cM = 0, cL = 0;    // sample counters for the spread MACs (+0x38, +0x3c, +0x40)
    int hS = 0, hM = 0, hL = 0;    // IR partition offset for the next spread MAC (+0x44, +0x48, +0x4c)
    int kS = 0, kM = 0, kL = 0;    // current slot (+0x50, +0x54, +0x58)
    std::vector<float> fdlS[2], fdlM[2], fdlL[2];   // 7x128, 7x1024, 200x8192
    std::vector<float> accS[2], accM[2], accL[2];   // 128, 1024, 8192
    std::vector<float> ovS[2], ovM[2], ovL[2];      // 64, 512, 4096
    std::vector<float> outS[2], outM[2], outL[2];   // 64, 512, 4096
    std::vector<float> fftZ;                        // FFT scratch (the audio thread's)

    // The large level's spread MACs (ours, not the plug-in's schedule; the same arithmetic): which (FDL slot, IR
    // partition) pairs the plug-in multiplies into accL between two blocks is fixed by its counters, so the pairs are
    // listed when a block starts (the counters replayed) and the work is done by bin range, each bin taking the pairs in
    // the plug-in's order: bit-identical, whichever thread does a range. A worker on another core does them (the result
    // is needed only at the next 4096-sample block); the audio thread takes ranges itself if the worker falls behind, and
    // finishes any left at the block. Without the worker (startLargeWorker never called) it keeps to an even pace.
    void startLargeWorker();
    ~Convol();
    Convol() = default;
    Convol(const Convol &) = delete;
    Convol &operator=(const Convol &) = delete;

    // ---- IR library emulation (one source entry + the derived entry linked to this module) ----
    std::vector<float> srcL, srcR;   // source entry +0x68/+0x70
    double srcRate = 44100.0;        // source entry +0x28
    IrParams irp;                    // derived entry parameters
    bool libDirty = false;           // derived/source entry +0x79
    bool swapRequest = false;        // derived entry +0x7a
    bool callbackSet = false;        // derived entry +0xc0 (set by reset)
    // Worker timing. >= 0: the rebuild completes this many process() calls after the library was
    // marked dirty (0 = at the start of the next process call). < 0: only when runWorker() is called.
    int workerDelay = 0;
    int workerCountdown = 0;

    void init(double rate);
    void reset();
    void prepare(double rate);
    void setControl(int i, float v);
    void config(const char *name, float v);
    void process();

    void setIr(const std::vector<float> &L, const std::vector<float> &R);  // 1000340ec
    void runWorker();   // one pass of the library thread: preprocess, build the idle bank, request swap
    // SPACE's worker thread (the library thread, for real): the idle bank built from the source with
    // these values (srcL/srcR are the worker's). The audio thread then sets swapRequest.
    // (p as the library entry holds it: a PITCH <= 0 comes back as 1, as the original's worker writes it.)
    void buildIdle(IrParams &p);
    void requestRebuild() { markDirty(); }

  private:
    static const int LCH = 128;                       // bins in a range
    static const int LRANGES = 2 * (LB / LCH);        // ranges a block (both channels)
    int planN = 0, planP[LMAX + 1] = {}, planH[LMAX + 1] = {};
    int planBank = 0;
    bool planStale = true;
    std::atomic<int> lNext{LRANGES}, lDone{LRANGES};
    std::atomic<int> lGen{0};
    std::atomic<bool> lQuit{false};
    std::thread lWorker;
    std::mutex lM;
    std::condition_variable lCv;
    std::vector<float> fftZw;                          // the worker's FFT scratch
    std::atomic<int> bJob{0};
    std::atomic<uint64_t> lFpcr{0};                    // the audio thread's floating point mode, for the worker                          // the large block's right channel: 1 open, 2 taken, 3 done
    void largeBlock(int c, float *z);                  // one channel's 4096-sample block (FFT, first partition, inverse)
    bool lHasWorker = false;
    int lSample = 0;                                   // samples into the current block's plan
    void planLarge();                                  // list the pairs, open the ranges
    void runRange(int q);                              // one bin range of one channel, every pair
    bool takeRange();                                  // claim and run one, if any left
    void finishLarge(bool compute);                    // every range done (or dropped), none in flight
    void clearState();                 // 10006fd08
    void update(int i);                // 10006ffa4
    void pushParam(int i);
    void markDirty();
    void buildBank(Bank &b, const ProcessedIr &ir);   // 10006f67c
    void convolve(float &l, float &r); // 100070144
};

}  // namespace sf
