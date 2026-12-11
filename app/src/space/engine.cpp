// SpaceFields engine framework - our own C++ written from spec/framework.md.
// Build: clang++ -std=c++17 -O2 -ffp-contract=off -c impl/engine.cpp
#include "engine.hpp"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <utility>

#include "chorus.hpp"
#include "convol.hpp"
#include "delay.hpp"
#include "distort.hpp"
#include "echo.hpp"
#include "freelfo.hpp"
#include "gain2.hpp"
#include "haas.hpp"
#include "io.hpp"
#include "loop.hpp"
#include "maxz.hpp"
#include "mix2.hpp"
#include "peq2.hpp"
#include "pflt.hpp"
#include "satur.hpp"
#include "synclfo.hpp"

namespace sf {

namespace {
struct ModDef { const char *name; int type; };
struct Link { int dm, dp, sm, sp; };
struct CfgDef { int m, port; const char *name; const char *value; };
struct Port { int m, p; };
#include "engine_tables.inc"

// NSString floatValue on these strings == (float)strtod (checked for every config/preset value).
float fv(const char *s) { return (float)std::strtod(s, nullptr); }

template <class T> uint8_t *u8(T *p) { return reinterpret_cast<uint8_t *>(p); }

thread_local Engine *g_cur = nullptr;
}  // namespace

// ---- random source trampolines -------------------------------------------------------------------
// IO's noise players take a float() source; the original value is (float)arc4random() * 2^-32.
float engineIoRand() {
    Engine *e = g_cur;
    uint32_t u = e->rnd_(e->rndCtx_);
    return (float)u * 2.3283064e-10f;
}
uint32_t engineLfoRand(void *ctx) {
    Engine *e = static_cast<Engine *>(ctx);
    return e->rnd_(e->rndCtx_);
}
uint32_t Engine::defaultRand(void *ctx) {
    uint32_t &x = static_cast<Engine *>(ctx)->xs_;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return x;
}

// ---- CTRL ---------------------------------------------------------------------------------------
static float ctrlStep(double sr, float &time) {
    if (!(time > 0.0f)) time = 0.5f;
    return (float)(1.0 / ((double)time * sr));
}
void Ctrl::init(double rate) {
    sr = rate;
    std::memset(active, 0, sizeof active);
    std::memset(linked, 0, sizeof linked);
    for (Rec &r : rec) { r.cur = 0; r.step = 0; r.target = 0; r.time = 0.5f; r.ret = 0; }
    for (Rec &r : rec) { r.cur = r.target; r.step = ctrlStep(sr, r.time); }
}
void Ctrl::reset() {
    std::memset(active, 0, sizeof active);
    std::memset(linked, 0, sizeof linked);
    for (Rec &r : rec) { r.cur = r.target; r.step = ctrlStep(sr, r.time); }
}
void Ctrl::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}
void Ctrl::config(int port, float v) {
    Rec &r = rec[port & 0xff];
    float *f = &r.cur + (port >> 8);
    if (*f == v) return;
    *f = v;
    if ((port >> 8) == 3) r.step = ctrlStep(sr, r.time);
}
void Ctrl::setTarget(int k, float v) {
    if (rec[k].target == v) return;
    rec[k].target = v;
    active[k] = 1;
}
void Ctrl::process() {
    // Linear slew of cur toward target by at most `step` per sample, for every active record in
    // ascending order (the original scans the flags with memchr).
    for (int k = 0; k < 100; ++k) {
        if (active[k] != 1) continue;
        Rec &r = rec[k];
        float t = r.target, c = r.cur;
        if (t > c) {
            float d = std::fmin(t - c, r.step);   // fminnm
            c = d + c;
            r.cur = c;
            if (c >= t) { r.cur = t; active[k] = 0; }
        } else if (t >= c) {                       // equal
            active[k] = 0;
        } else {
            float d = std::fmin(c - t, r.step);
            c = c - d;
            r.cur = c;
            if (c <= t) { r.cur = t; active[k] = 0; }
        }
    }
}

// ---- module helpers -----------------------------------------------------------------------------
static void *createModule(int type, double sr, double tempo, const Resources &res, Engine *e) {
    switch (type) {
    case T_CTRL: { auto *m = new Ctrl; m->init(sr); return m; }
    case T_IO: { auto *m = new Io; m->init(sr, res.noise, res.nnoise, engineIoRand); return m; }
    case T_PEQ2: { auto *m = new Peq2; m->init(sr); return m; }
    case T_LOOP: { auto *m = new Loop; m->init(sr, tempo); return m; }
    case T_CONVOL: { auto *m = new Convol; m->stub = res.sharedConvol; m->init(sr); return m; }
    case T_MAXZ: { auto *m = new Maxz; m->init(sr); return m; }
    case T_SYNCLFO: {
        auto *m = new SyncLfo;
        m->rand32 = engineLfoRand; m->randCtx = e;
        m->init(sr, tempo, res.lfo, res.nlfo);
        return m;
    }
    case T_FREELFO: { auto *m = new FreeLfo; m->init(sr, res.lfo, res.nlfo); return m; }
    case T_MIX2: { auto *m = new Mix2; m->init(sr); return m; }
    case T_GAIN2: { auto *m = new Gain2; m->init(sr); return m; }
    case T_ECHO: { auto *m = new Echo; m->init(sr, tempo); return m; }
    case T_DELAY: { auto *m = new Delay; m->init(sr); return m; }
    case T_CHORUS: { auto *m = new Chorus; m->init(sr); return m; }
    case T_SATUR: { auto *m = new Satur; m->init(sr); return m; }
    case T_DISTORT: { auto *m = new Distort; m->init(sr); return m; }
    case T_HAAS: { auto *m = new Haas; m->init(sr); return m; }
    case T_PFLT: { auto *m = new Pflt; m->init(sr); return m; }
    }
    return nullptr;
}

#define SF_EACH(X)                                                                                  \
    X(T_CTRL, Ctrl) X(T_IO, Io) X(T_PEQ2, Peq2) X(T_LOOP, Loop) X(T_CONVOL, Convol) X(T_MAXZ, Maxz) \
    X(T_SYNCLFO, SyncLfo) X(T_FREELFO, FreeLfo) X(T_MIX2, Mix2) X(T_GAIN2, Gain2) X(T_ECHO, Echo)   \
    X(T_DELAY, Delay) X(T_CHORUS, Chorus) X(T_SATUR, Satur) X(T_DISTORT, Distort) X(T_HAAS, Haas)   \
    X(T_PFLT, Pflt)

static void destroyModule(int type, void *p) {
    switch (type) {
#define X(T, S) case T: delete static_cast<S *>(p); break;
        SF_EACH(X)
#undef X
    }
}

void Engine::resetModule(int i) {
    void *p = mods_[i].obj;
    switch (mods_[i].type) {
#define X(T, S) case T: static_cast<S *>(p)->reset(); break;
        SF_EACH(X)
#undef X
    }
}

void Engine::processModule(int i) {
    void *p = mods_[i].obj;
    if (mods_[i].type == T_CONVOL && res_.sharedConvol) return;
    switch (mods_[i].type) {
#define X(T, S) case T: static_cast<S *>(p)->process(); break;
        SF_EACH(X)
#undef X
    }
}

// Signal port n of a module (the original: struct + base + 4n; FUN_100015aa0).
float *Engine::sigPort(int mod, int n) {
    void *p = mods_[mod].obj;
    switch (mods_[mod].type) {
    case T_IO: return &static_cast<Io *>(p)->sig[n];
    case T_PEQ2: { auto *m = static_cast<Peq2 *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_LOOP: { auto *m = static_cast<Loop *>(p); return n < 4 ? &m->in[n] : &m->out[n - 4]; }
    case T_CONVOL: { auto *m = static_cast<Convol *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_MAXZ: {
        auto *m = static_cast<Maxz *>(p);
        return n < 2 ? &m->in[n] : n < 4 ? &m->fi[n - 2] : &m->out[n - 4];
    }
    case T_MIX2: { auto *m = static_cast<Mix2 *>(p); return n < 4 ? &m->in[n] : &m->out[n - 4]; }
    case T_GAIN2: { auto *m = static_cast<Gain2 *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_ECHO: { auto *m = static_cast<Echo *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_DELAY: { auto *m = static_cast<Delay *>(p); return n == 0 ? &m->in : &m->tap0; }
    case T_CHORUS: { auto *m = static_cast<Chorus *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_SATUR: { auto *m = static_cast<Satur *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_DISTORT: { auto *m = static_cast<Distort *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_HAAS: { auto *m = static_cast<Haas *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    case T_PFLT: { auto *m = static_cast<Pflt *>(p); return n < 2 ? &m->in[n] : &m->out[n - 2]; }
    }
    return nullptr;
}

// Control port n and its changed flag (FUN_100015b58 / FUN_100015c5c).
Engine::PortRef Engine::ctlPort(int mod, int n) {
    void *p = mods_[mod].obj;
    switch (mods_[mod].type) {
    case T_CTRL: { auto *m = static_cast<Ctrl *>(p); return {m->port(n), m->flag(n)}; }
#define CTL(T, S, F) case T: { auto *m = static_cast<S *>(p); return {&m->ctl[n], u8(&m->F[n])}; }
    CTL(T_IO, Io, dirty)
    CTL(T_PEQ2, Peq2, dirty)
    CTL(T_LOOP, Loop, dirty)
    CTL(T_CONVOL, Convol, dirty)
    CTL(T_MAXZ, Maxz, dirty)
    CTL(T_SYNCLFO, SyncLfo, dirty)
    CTL(T_FREELFO, FreeLfo, dirty)
    CTL(T_MIX2, Mix2, dirty)
    CTL(T_ECHO, Echo, flag)
    CTL(T_DELAY, Delay, dirty)
    CTL(T_CHORUS, Chorus, flag)
    CTL(T_SATUR, Satur, dirty)
    CTL(T_DISTORT, Distort, dirty)
    CTL(T_HAAS, Haas, flag)
    CTL(T_PFLT, Pflt, dirty)
#undef CTL
    case T_GAIN2: { auto *m = static_cast<Gain2 *>(p); return {&m->gain, u8(&m->dirty)}; }
    }
    return {nullptr, nullptr};
}

// Control-Params-Config entry: the type's set-control function (FUN_100015d64) by port.
void Engine::configPort(int mod, int port, const char *name, float v) {
    void *p = mods_[mod].obj;
    switch (mods_[mod].type) {
    case T_CTRL: static_cast<Ctrl *>(p)->config(port, v); break;
#define X(T, S) case T: static_cast<S *>(p)->config(name, v); break;
        X(T_IO, Io) X(T_PEQ2, Peq2) X(T_LOOP, Loop) X(T_CONVOL, Convol) X(T_MAXZ, Maxz)
        X(T_SYNCLFO, SyncLfo) X(T_FREELFO, FreeLfo) X(T_MIX2, Mix2) X(T_GAIN2, Gain2) X(T_ECHO, Echo)
        X(T_DELAY, Delay) X(T_CHORUS, Chorus) X(T_SATUR, Satur) X(T_DISTORT, Distort) X(T_HAAS, Haas)
        X(T_PFLT, Pflt)
#undef X
    }
}

// ---- construction ---------------------------------------------------------------------------------
Engine::Engine(const Resources &res, IrProvider ir, Rand32 rnd, void *rndCtx)
    : res_(res), ir_(std::move(ir)), rnd_(rnd ? rnd : defaultRand), rndCtx_(rnd ? rndCtx : this) {
    Engine *saved = g_cur;
    g_cur = this;

    // FUN_10002547c: rate 44100, tempo 120, beat 0, not playing, P[] = 0, algorithm -1.
    tempo_ = 120.0;
    inc_ = (tempo_ * 0.016666666666666666) / kRate;
    beat_ = 0.0;
    fadeTime_ = 1.0f;
    fadeStep_ = (float)(1.0 / kRate);

    // FUN_100025758: modules (create + init in vector order), aliases, config, links, algorithms.
    const int n = int(sizeof kModules / sizeof kModules[0]);
    mods_.resize(n);
    for (int i = 0; i < n; ++i) {
        mods_[i].type = kModules[i].type;
        mods_[i].obj = createModule(kModules[i].type, kRate, tempo_, res_, this);
        if (kModules[i].type == T_CTRL) ctrl_ = static_cast<Ctrl *>(mods_[i].obj);
        if (kModules[i].type == T_IO) io_ = mods_[i].obj;
        if (kModules[i].type == T_CONVOL) convol_ = mods_[i].obj;
    }
    for (int i = 0; i < n; ++i) {
        const int t = mods_[i].type;
        void *o = mods_[i].obj;
        if (t == T_LOOP) loops_.push_back(o);
        if (t == T_SYNCLFO) syncLfos_.push_back(o);
        if (t == T_CONVOL && res_.sharedConvol) continue;
        switch (t) {
#define X(T, S) case T: run_.push_back({[](void *q) { static_cast<S *>(q)->process(); }, o}); break;
            SF_EACH(X)
#undef X
        }
    }
    for (const CfgDef &c : kConfig) configPort(c.m, c.port, c.name, fv(c.value));
    for (const Link &l : kStaticSignal) sSig_.push_back({sigPort(l.dm, l.dp), sigPort(l.sm, l.sp)});
    for (const Link &l : kStaticControl) {
        PortRef d = ctlPort(l.dm, l.dp);
        sCtl_.push_back({d.v, d.flag, ctlPort(l.sm, l.sp).v});
    }
    auto setup = [&](Matrix &m, const Port *dst, int nd, const Port *src, int ns, bool control) {
        m.nd = nd; m.ns = ns;
        for (int j = 0; j < nd; ++j)
            m.dst.push_back(control ? ctlPort(dst[j].m, dst[j].p) : PortRef{sigPort(dst[j].m, dst[j].p), nullptr});
        for (int i = 0; i < ns; ++i) m.src.push_back(control ? ctlPort(src[i].m, src[i].p).v : sigPort(src[i].m, src[i].p));
        for (auto &s : m.slot) s.assign(size_t(nd) * ns, 0.0f);
        m.rowOn.assign(ns, 0);
        m.acc.assign(nd, 0.0f);
        m.tmp.assign(nd, 0.0f);
        m.inOff.assign(size_t(nd) + 1, 0);
        m.cache = -1.0f;
    };
    const int sd = int(sizeof kAlgSigDst / sizeof kAlgSigDst[0]), ss = int(sizeof kAlgSigSrc / sizeof kAlgSigSrc[0]);
    const int cd = int(sizeof kAlgCtlDst / sizeof kAlgCtlDst[0]), cs = int(sizeof kAlgCtlSrc / sizeof kAlgCtlSrc[0]);
    setup(mSig_, kAlgSigDst, sd, kAlgSigSrc, ss, false);
    setup(mCtl_, kAlgCtlDst, cd, kAlgCtlSrc, cs, true);
    algSig_.assign(size_t(sd) * ss, 0.0f);
    algCtl_.assign(size_t(cd) * cs, 0.0f);
    for (int i = 0; i < ss; ++i)
        for (int j = 0; j < sd; ++j) algSig_[size_t(i) * sd + j] = fv(kAlgSigGain[i][j]);
    for (int i = 0; i < cs; ++i)
        for (int j = 0; j < cd; ++j) algCtl_[size_t(i) * cd + j] = fv(kAlgCtlGain[i][j]);

    // allocateRenderResources -> FUN_1000796a8: dirty, reset every module in vector order, counter+1.
    dirty_ = true;
    for (int i = 0; i < n; ++i) resetModule(i);
    ++counter_;

    g_cur = saved;
}

Engine::~Engine() {
    for (Slot &s : mods_) destroyModule(s.type, s.obj);
}

int Engine::moduleCount() const { return int(mods_.size()); }
const char *Engine::moduleName(int i) const { return kModules[i].name; }
int Engine::moduleType(int i) const { return mods_[i].type; }
void *Engine::module(int i) const { return mods_[i].obj; }
Ctrl &Engine::ctrl() { return *ctrl_; }

// ---- parameters / state ----------------------------------------------------------------------------
float Engine::round1000(float v) {
    float t = std::round(v * 1000.0f);        // frinta: half away from zero
    return (float)((double)t * 0.001);
}

void Engine::setParam(int i, float v) {
    if (i < 0 || i >= kApp) return;
    if (i == 0) v = (float)(int)((float)(1 - 1) * v);   // algorithm index: (count-1)*v, count = 1
    float vr = round1000(v);
    if (app_[i] == vr) return;
    app_[i] = vr;
    if (i < kP) P_[i] = vr;
    dirty_ = true;
}

static std::string pctDecode(const std::string &s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size()) {
            o += char(std::strtol(s.substr(i + 1, 2).c_str(), nullptr, 16));
            i += 2;
        } else {
            o += s[i];
        }
    }
    return o;
}

void Engine::loadValues(const float *in) {
    for (int j = 0; j < kP; ++j) {
        const float x = in[j];
        const bool ok = j == 0 ? (x >= 0.0f && x <= 99.0f) : (x >= 0.0f && x <= 1.0f);
        app_[j] = P_[j] = round1000(ok ? x : 0.0f);
    }
    dirty_ = true;
}

bool Engine::loadState(const std::string &s) {
    // "010:" + "010:name:irname:h0,..,h12,//" + "010:v0,..,v149,//" (side 0) + "010:...,//" (side 1)
    std::vector<std::string> rec;
    size_t pos = 0;
    while (true) {
        size_t e = s.find("//", pos);
        if (e == std::string::npos) break;
        rec.push_back(s.substr(pos, e - pos));
        pos = e + 2;
    }
    if (rec.size() < 2) return false;
    // header: skip "010:" "010:", then name, irname
    std::string h = rec[0];
    std::vector<std::string> hf;
    size_t q = 0;
    for (int k = 0; k < 4; ++k) {
        size_t c = h.find(':', q);
        if (c == std::string::npos) return false;
        hf.push_back(h.substr(q, c - q));
        q = c + 1;
    }
    const std::string irname = pctDecode(hf[3]);
    // side 0
    std::string b = rec[1];
    size_t c0 = b.find(':');
    if (c0 == std::string::npos) return false;
    b = b.substr(c0 + 1);
    float v[kP] = {};
    size_t p = 0;
    for (int j = 0; j < kP; ++j) {
        size_t c = b.find(',', p);
        if (c == std::string::npos) break;
        float x = fv(b.substr(p, c - p).c_str());
        p = c + 1;
        bool ok = j == 0 ? (x >= 0.0f && x <= 99.0f) : (x >= 0.0f && x <= 1.0f);
        v[j] = round1000(ok ? x : 0.0f);
    }
    // FUN_100022b34: IR first (synchronous here; asynchronous worker in the original), then P[].
    irName_ = irname;
    if (ir_ && convol_) {
        std::vector<float> L, R;
        if (ir_(irname, L, R)) static_cast<Convol *>(convol_)->setIr(L, R);
    }
    for (int j = 0; j < kP; ++j) { app_[j] = v[j]; P_[j] = v[j]; }
    dirty_ = true;
    return true;
}

// ---- clock / transport --------------------------------------------------------------------------
void Engine::setBpm(double bpm) {
    if (tempo_ == bpm) return;
    tempo_ = bpm;
    for (Slot &s : mods_) {
        if (s.type == T_LOOP) static_cast<Loop *>(s.obj)->setTempo(bpm);
        else if (s.type == T_ECHO) static_cast<Echo *>(s.obj)->setTempo(bpm);
        else if (s.type == T_SYNCLFO) static_cast<SyncLfo *>(s.obj)->setTempo(bpm);
    }
    inc_ = (tempo_ * 0.016666666666666666) / kRate;
}

void Engine::setBeat(double b) {
    if (beat_ == b) return;
    beat_ = b;
}

void Engine::setPlaying(bool on) {
    playing_ = on;
    for (Slot &s : mods_) {
        if (s.type == T_LOOP) static_cast<Loop *>(s.obj)->setPlaying(on);
        else if (s.type == T_SYNCLFO) static_cast<SyncLfo *>(s.obj)->setPlaying(on);
    }
}

void Engine::beginBlock(const BlockInfo &bi) {
    Engine *saved = g_cur;
    g_cur = this;
    blockSeen_ = true;
    double hb = 0.0;
    if (bi.hasMusicalContext) { setBpm(bi.tempo); hb = bi.beat; }
    bool stoppedPath = true;
    if (bi.hasTransport && !(hb < 0.0) && hb != prevBeat_) {
        prevBeat_ = hb;
        if (bi.transportFlags & 10u) {
            stoppedPath = false;
            setBeat(hb);
            if (!appD_) { appE_ = false; appD_ = true; setPlaying(true); }
        }
    } else {
        prevBeat_ = hb;
    }
    if (stoppedPath && !appE_) {
        appE_ = true; appD_ = false;
        setBeat(0.0);
        setPlaying(true);
    }
    g_cur = saved;
}

// ---- algorithms -----------------------------------------------------------------------------------
void Engine::selectAlgorithm(int index) {
    algId_ = index;
    const int id = (index >= 0 && index < 1) ? 0 : -1;   // getAlgorithmsIdByIndex: one algorithm, Id 0
    if (id != 0) return;                                  // no algorithm with that Id: nothing changes
    mSig_.slot[c_] = algSig_;
    mCtl_.slot[c_] = algCtl_;
    ++slotGen_;
    pending_ = true;
}

void Engine::stepFade() {   // FUN_10005d5f4, end of every tick
    if (fading_) {
        x_ = fadeStep_ + x_;
        if (x_ >= 1.0f) { fading_ = false; x_ = 0.0f; std::swap(a_, b_); }
    } else if (pending_) {
        pending_ = false; fading_ = true;
        std::swap(b_, c_);
    }
}

void Engine::rebuild(Matrix &m) {   // FUN_10005d6d4 / FUN_10005d7ec
    // The original works the whole matrix out (cur = A*(1-x) + B*x, vDSP_vsmsma), sums each source's row (vDSP_sve) and
    // routes the non-zero weights of the rows whose sum is above 0. Only the entries non-zero in A or B can be non-zero
    // (the others are 0 whatever x is, and a 0 changes no sum), so those alone are worked out: the same products, the
    // same sums in the same order. (During a crossfade this runs every sample.)
    const float x = x_;
    const bool single = x <= 0.0f;
    const float *A = m.slot[a_].data(), *B = m.slot[b_].data();
    if (m.uA != a_ || m.uB != (single ? -1 : b_) || m.uGen != slotGen_) {
        m.uA = a_; m.uB = single ? -1 : b_; m.uGen = slotGen_;
        m.uk.clear(); m.ui.clear();
        for (int i = 0; i < m.ns; ++i)
            for (int j = 0; j < m.nd; ++j) {
                const int k = i * m.nd + j;
                if (A[k] != 0.0f || (!single && B[k] != 0.0f)) { m.uk.push_back(k); m.ui.push_back(i); }
            }
        const int U = int(m.uk.size());
        m.uv.resize(size_t(U));
        // the same entries by destination, sources in order
        m.ud.clear();
        for (int j = 0; j < m.nd; ++j)
            for (int u = 0; u < U; ++u)
                if (m.uk[size_t(u)] % m.nd == j) m.ud.push_back(u);
        m.udOff.assign(size_t(m.nd) + 1, 0);
        for (int u = 0; u < U; ++u) ++m.udOff[size_t(m.uk[size_t(u)] % m.nd) + 1];
        for (int j = 0; j < m.nd; ++j) m.udOff[size_t(j) + 1] += m.udOff[size_t(j)];
        m.in.resize(size_t(U));
    }
    const int U = int(m.uk.size());
    const int *uk = m.uk.data(), *ui = m.ui.data();
    float *uv = m.uv.data();
    if (single) for (int u = 0; u < U; ++u) uv[u] = A[uk[u]];
    else {
        const float omx = 1.0f - x;
        for (int u = 0; u < U; ++u) uv[u] = A[uk[u]] * omx + B[uk[u]] * x;
    }
    uint8_t *on = m.rowOn.data();
    std::fill(m.rowOn.begin(), m.rowOn.end(), 0);
    for (int u = 0; u < U;) {   // row sums, each row's entries in order
        const int i = ui[u];
        float sum = 0.0f;
        for (; u < U && ui[u] == i; ++u) sum += uv[u];
        on[i] = sum > 0.0f;
    }
    // the weights routed, by destination (sources in order: each destination's sum is its own, the same additions)
    const int *ud = m.ud.data(), *udOff = m.udOff.data();
    int *off = m.inOff.data();
    Matrix::In *in = m.in.data();
    int w = 0;
    for (int j = 0; j < m.nd; ++j) {
        off[j] = w;
        for (int t = udOff[j]; t < udOff[j + 1]; ++t) {
            const int u = ud[t];
            if (uv[u] != 0.0f && on[ui[u]]) in[w++] = {m.src[size_t(ui[u])], uv[u]};
        }
    }
    off[m.nd] = w;
}

void Engine::runMatrix(Matrix &m, bool control) {   // FUN_10005d904 / FUN_10005da14
    // Same arithmetic as the dense original (acc = w*s + acc over the sources in order, from 0), over the
    // non-zero weights only: a zero weight adds +0, which changes nothing.
    if (m.cache != x_) { m.cache = x_; rebuild(m); }
    const Matrix::In *in = m.in.data();
    const int *off = m.inOff.data();
    float *acc = m.acc.data();
    for (int j = 0; j < m.nd; ++j) {   // (every source read before any destination is written, as ever)
        float v = 0.0f;
        for (int k = off[j], e = off[j + 1]; k < e; ++k) v = in[k].w * (*in[k].s) + v;
        acc[j] = v;
    }
    if (!control) {
        for (int j = 0; j < m.nd; ++j) *m.dst[j].v = m.acc[j];
        return;
    }
    for (int j = 0; j < m.nd; ++j) {                                     // vDSP_vclip 0..1
        float v = m.acc[j];
        if (v < 0.0f) v = 0.0f; else if (v > 1.0f) v = 1.0f;
        if (*m.dst[j].v != v) { *m.dst[j].v = v; *m.dst[j].flag = 1; }
    }
}

void Engine::dirtyCheck() {   // FUN_10007975c
    if (++counter_ != 400) return;
    counter_ = 0;
    if (!dirty_) return;
    dirty_ = false;
    const int ai = (int)P_[0];
    if (algId_ != ai) selectAlgorithm(ai);
    for (int k = 1; k < kP; ++k)
        if (ctrl_->target(k) != P_[k]) ctrl_->setTarget(k, P_[k]);
}

// ---- one sample (FUN_100025c64) --------------------------------------------------------------------
void Engine::tick(float &l, float &r) {
    Engine *saved = g_cur;
    g_cur = this;
    if (!blockSeen_) beginBlock(BlockInfo());
    dirtyCheck();
    for (void *o : loops_) static_cast<Loop *>(o)->beat = beat_;          // FUN_10006ef84
    for (void *o : syncLfos_) static_cast<SyncLfo *>(o)->beat = beat_;
    Io *io = static_cast<Io *>(io_);
    io->hostIn[0] = l;                                        // FUN_10006f01c
    io->hostIn[1] = r;
    for (const SigLink &k : sSig_) *k.dst = *k.src;           // FUN_10005d650
    for (const CtlLink &k : sCtl_)                            // FUN_10005d684
        if (*k.dst != *k.src) { *k.dst = *k.src; *k.flag = 1; }
    runMatrix(mSig_, false);                                  // FUN_10005d904
    runMatrix(mCtl_, true);                                   // FUN_10005da14
    for (const Run &m : run_) m.fn(m.obj);                    // FUN_10006f0d4 (processModule, resolved)
    l = io->hostOut[0];                                       // FUN_10006f024
    r = io->hostOut[1];
    stepFade();                                               // FUN_10005d5f4
    if (playing_) beat_ = inc_ + beat_;
    g_cur = saved;
}

}  // namespace sf
