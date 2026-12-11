// SpaceFields engine framework (our own reconstruction from spec/framework.md).
// Compile with -ffp-contract=off.
//
// What this owns:
//   - the 35 modules of modules-config.plist "Modules-Vector", processed in the order the original
//     gets from enumerating that NSDictionary (NOT file order, NOT sorted; see the spec);
//   - CTRL (type 0), implemented here (struct Ctrl);
//   - the static links (Static-Connections-Signal / -Control) and the two algorithm matrices
//     (algorithms-config.plist "Default": Signals / Controls) with the 1 s algorithm crossfade;
//   - the app value array, the engine's P[] array, the 400-tick dirty check;
//   - the beat clock, tempo, transport (block-start logic of the render block);
//   - the SpaceFieldsState parser (side-0 values and the IR name).
//
// The module structs come from impl/<type>.hpp (written by the other analysts). The engine touches
// their ports directly (as the original does: links write the port float and set the port's
// changed flag; they never call a setter). The binding table is in engine.cpp (bind*()).
//
// Engine inputs the caller must supply (all explicit):
//   - Resources: the LFO tables (bank order 0 sine, 1 triangle, 2 saw, 3 square) and the noise bank;
//   - IrProvider: IR name -> float L/R (as AURAppIrLib loads it; see convol.hpp loadLibraryIr);
//   - Rand32: the random source. The original calls arc4random() (process-wide, unseeded, not
//     reproducible) from SYNCLFO (RAND > 0) and from the IO noise players (every IO reset). Here a
//     single engine-wide generator is called in exactly the original's call order. Default: a fixed
//     xorshift32 (repeatable, NOT the original's numbers).
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "freelfo.hpp"  // LfoTable
#include "io.hpp"       // NoiseSample
#include "convol.hpp"

namespace sf {

enum ModType {
    T_CTRL = 0, T_IO, T_PEQ2, T_LOOP, T_CONVOL, T_MAXZ, T_SYNCLFO, T_FREELFO, T_MIX2, T_GAIN2,
    T_ECHO, T_DELAY, T_CHORUS, T_SATUR, T_DISTORT, T_HAAS, T_PFLT, T_COUNT
};

// CTRL (module type 0; original init 10002407c, reset 10002413c, prepare 1000241b4, set target
// 100024238, config 100024268, process 1000242d0; struct 0x8a0 bytes).
// 100 records C00..C99, each { cur, step, target, time, ret } (orig +0xd0 + 0x14*k).
// Control port number = k | suffix << 8, suffix 0 "" = cur (the output), 1 "&STEP" = step,
// 2 "&A" = target, 3 "&TIME" = slew time in s, 4 "&RET" = ret (value fed back from a module, UI only).
// active[k] (orig +0x08 + k): slewing; linked[k] (orig +0x6c + k): changed flag set by static links.
struct Ctrl {
    struct Rec { float cur, step, target, time, ret; };
    double sr = 0;
    uint8_t active[100] = {};
    uint8_t linked[100] = {};
    Rec rec[100];

    void init(double rate);
    void reset();
    void prepare(double rate);
    void config(int port, float v);       // port = k | suffix<<8 (100024268)
    void setTarget(int k, float v);       // 100024238 (dirty-check push)
    float target(int k) const { return rec[k].target; }
    float *port(int p) { return &rec[p & 0xff].cur + (p >> 8); }
    uint8_t *flag(int p) { return &linked[p & 0xff]; }
    void process();
};

struct Resources {
    const LfoTable *lfo = nullptr;  int nlfo = 0;
    const NoiseSample *noise = nullptr;  int nnoise = 0;
    // SPACE: the units share one reverb. The engine's CONVOL is then only its ports (no buffers, never
    // processed); the owner sums every unit's CONVOL input into the shared one and hands its output back.
    bool sharedConvol = false;
};

using IrProvider = std::function<bool(const std::string &irName, std::vector<float> &L, std::vector<float> &R)>;
using Rand32 = uint32_t (*)(void *ctx);

// Host block information, the inputs of the render block's transport logic (FUN_10003d5b0).
struct BlockInfo {
    bool hasMusicalContext = false;  // host provided musicalContextBlock and it returned YES
    double tempo = 120.0;            // its tempo
    double beat = 0.0;               // its currentBeatPosition
    bool hasTransport = false;       // host provided transportStateBlock
    unsigned transportFlags = 0;     // AUHostTransportStateFlags (2 = moving, 8 = cycling)
};

class Engine {
public:
    static constexpr double kRate = 44100.0;   // the engine always runs at 44100 (FUN_100025520)
    static constexpr int kApp = 150;           // app values per side
    static constexpr int kP = 100;             // engine P[] (P[0] = algorithm index, P[k] -> CTRL Ck)

    // Builds everything the way allocateRenderResources does: engine init (tempo 120), module
    // creation + init in vector order, Control-Params-Config, links, algorithms, then the
    // "allocate" step (dirty = 1, reset of every module in vector order, tick counter = 1).
    // No state is loaded: call loadState() (the AU applies the birth state at this point).
    Engine(const Resources &res, IrProvider ir, Rand32 rnd = nullptr, void *rndCtx = nullptr);
    ~Engine();
    Engine(const Engine &) = delete;
    Engine &operator=(const Engine &) = delete;

    // SpaceFieldsState / preset string. Applies side 0 (values 0..99 -> app values -> P[]),
    // loads the named IR through the provider into CONVOL, sets the dirty flag. Takes effect at the
    // next 400-tick check. (The AU does this asynchronously on the main queue; see the spec.)
    bool loadState(const std::string &s);
    // SPACE: side 0's values v[0..99] as a state carries them (same checks and 0.001 rounding), no IR.
    void loadValues(const float *v);
    // App value i (0..149; i = CTRL port Ci for 1..99) from a normalised AU value (kind-0
    // parameters; also how fullState values land). Rounded to 0.001; no effect if unchanged.
    void setParam(int i, float normalised);
    // Host tempo (FUN_10002596c): when different, every LOOP/ECHO/SYNCLFO gets setTempo in vector
    // order and the beat increment is recomputed. Normally driven by beginBlock().
    void setBpm(double bpm);
    // Render-block start: tempo from the musical context, beat re-sync / transport logic.
    // If never called, the first tick() calls it with a default BlockInfo (no host context).
    void beginBlock(const BlockInfo &b);
    // One sample.
    void tick(float &l, float &r);

    // Introspection
    int moduleCount() const;
    const char *moduleName(int i) const;
    int moduleType(int i) const;
    void *module(int i) const;
    Ctrl &ctrl();
    Convol *convol() const { return static_cast<Convol *>(convol_); }
    double beat() const { return beat_; }
    float appValue(int i) const { return app_[i]; }
    float P(int i) const { return P_[i]; }
    float fadePos() const { return x_; }

private:
    struct Slot { int type; void *obj; };
    struct PortRef { float *v; uint8_t *flag; };
    struct SigLink { float *dst; const float *src; };
    struct CtlLink { float *dst; uint8_t *flag; const float *src; };
    struct Matrix {
        int nd = 0, ns = 0;
        std::vector<PortRef> dst;           // destination ports (+ changed flag for controls)
        std::vector<const float *> src;     // source ports
        std::vector<float> slot[3];         // the three algorithm slots [src*nd + dst]
        std::vector<uint8_t> rowOn;         // row sum > 0 (orig +0xd0 / +0xd8)
        std::vector<float> acc, tmp;
        float cache = -1.0f;                // orig +0x8c / +0x90
        std::vector<int> uk;                // the entries non-zero in slot A or B (src * nd + dst, in order)
        std::vector<float> uv;              // their weights now (the original's matrix in use, orig +0xb0 / +0xc8)
        int uA = -1, uB = -1;               // the slots uk is for (uB -1: A alone)
        unsigned uGen = ~0u;
        std::vector<int> ui;                // their sources
        std::vector<int> ud, udOff;         // the same entries by destination: ud[udOff[j] .. udOff[j + 1])
        struct In { const float *s; float w; };
        std::vector<In> in;                 // the same weights by destination (sources in order), values copied
        std::vector<int> inOff;             // destination j's: in[inOff[j] .. inOff[j + 1])
    };
    struct Run { void (*fn)(void *); void *obj; };
    std::vector<Run> run_;                  // processModule, resolved once (vector order)
    std::vector<void *> loops_, syncLfos_;  // the modules that take the beat

    float *sigPort(int mod, int port);
    PortRef ctlPort(int mod, int port);
    void configPort(int mod, int port, const char *name, float v);
    void resetModule(int i);
    void processModule(int i);
    void rebuild(Matrix &m);
    void runMatrix(Matrix &m, bool control);
    void selectAlgorithm(int index);
    void stepFade();
    void dirtyCheck();
    void setPlaying(bool on);
    void setBeat(double b);
    static float round1000(float v);
    static uint32_t defaultRand(void *ctx);

    std::vector<Slot> mods_;
    Ctrl *ctrl_ = nullptr;
    void *io_ = nullptr;
    void *convol_ = nullptr;
    std::vector<SigLink> sSig_;
    std::vector<CtlLink> sCtl_;
    Matrix mSig_, mCtl_;
    std::vector<float> algSig_, algCtl_;
    unsigned slotGen_ = 0;   // (counts the slots' rewrites)   // algorithm Id 0 ("Default") gains

    // algorithm crossfade (orig +0x6c..+0x98)
    int a_ = 0, b_ = 1, c_ = 2;
    bool pending_ = false, fading_ = false;
    float x_ = 0.0f, fadeTime_ = 1.0f, fadeStep_ = 0.0f;
    int algId_ = -1;                       // orig +0x68 (stores the INDEX that was asked for)

    // parameters
    float app_[kApp] = {};
    float P_[kP] = {};
    bool dirty_ = false;
    int counter_ = 0;

    // clock
    double tempo_ = 120.0, beat_ = 0.0, inc_ = 0.0;
    bool playing_ = false;
    bool blockSeen_ = false;
    double prevBeat_ = 0.0;
    bool appD_ = false, appE_ = false;    // app +0xd / +0xe transport latches

    Resources res_;
    IrProvider ir_;
    Rand32 rnd_;
    void *rndCtx_;
    uint32_t xs_ = 2463534242u;
    std::string irName_;

    friend float engineIoRand();
    friend uint32_t engineLfoRand(void *);
};

}  // namespace sf
