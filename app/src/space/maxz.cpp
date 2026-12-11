// Our implementation of MAXZ (the recording AGC) from spec/maxz.md.
#include "maxz.hpp"
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace sf {

namespace {
const double kDbToNeper = 0x1.d791c5f888822p-4;   // ln(10)/20
const double kThrHoldSec = 0x1.eb851eb851eb8p-6;  // 0.03
const double kFiBufSec = 0x1.999999999999ap-4;    // 0.1
const double kFbLevScale = 0x1.fd70a3d70a3d7p-1; // 0.995
const double kThrScale = 0x1.1eb851eb851ecp-2;    // 0.28
const double kFbDlyMax = 0x1.9930be0ded289p-4;    // 0.0999
const double kFbEnvFloor = 0x1.12e0be826d695p-30; // 1e-9
const double kFbGlide = 0x1.e1094d643f784p-28;    // 7e-9 seconds per sample
const float  kSpeedPreset[3] = {0.0f, 0.5f, 1.0f};

// 4-point, 2nd-order interpolator weights (newest sample first)
const double kI0 = -0x1.b51feb59f1b40p-3, kI1 = 0x1.b44c2ed58d615p-3;
const double kI2 = 0x1.0b87dd8b9185cp-2, kI3 = 0x1.fb78b0712f98cp-3;
const double kI4 = 0x1.b181b3751e11ep-2, kI5 = 0x1.3a1c7c4198718p-4;

int tenths(float x) { return (int)std::lround(x * 10.0f); }           // round half away
float dbToLin(float db) { return std::exp((float)((double)db * kDbToNeper)); }
float dbRangeToLin(float a, float lo, float hi) {                      // linear-in-dB sweep
    float db = std::fma(hi - lo, a, lo);
    return std::exp((float)((double)db * kDbToNeper));
}
float logSweep(float a, float lo, float hi) {                           // lo..hi, log-shaped
    float l = std::log10((float)std::fma((double)a, -9.0, 10.0));
    double span = (double)(hi - lo);
    return (float)(std::fma(-(double)l, span, span) + (double)lo);
}
float interp4(float a, float b, float c, float d, float t) {
    float u = t - 0.5f;
    double sbc = (double)(c + b), sad = (double)(d + a);
    double k2 = std::fma(sad, kI1, sbc * kI0);
    double k1 = std::fma((double)(d - a), kI3, (double)(c - b) * kI2);
    double du = (double)u;
    double acc = std::fma(k2, du, k1);
    double k0 = std::fma(sad, kI5, sbc * kI4);
    return (float)std::fma(acc, du, k0);
}

const char *kNames[Maxz::NCTL] = {
    "GAINATT", "RETTHR", "RETHOLD", "FBFREQ", "FBLEV", "THRESHOLD", "ATTACK", "HOLD", "RELEASE",
    "MAXSPEED", "MAXMODE", "@THRMIN", "@THRMAX", "@ATTMIN", "@ATTMAX", "@HOLDMIN", "@HOLDMAX",
    "@RELMIN", "@RELMAX", "@RMSLOW", "@RMSHIGH", "@RMSTIMES", "@RMSTIMEA", "@AMPLIMIT",
    "@LIMATTACK", "@LIMRELEASE", "@LIMHOLD", "@DLYSMPL", "@GDLYSMPL", "@FDLYSMPL"};
} // namespace

Maxz::~Maxz() { std::free(fiBufL); std::free(fiBufR); }

void Maxz::config(const char *name, float v) {
    for (int i = 0; i < NCTL; ++i)
        if (std::strcmp(name, kNames[i]) == 0) { setControl(i, v); return; }
}

void Maxz::init(double rate) {
    sr = rate;
    for (bool &f : dirty) f = false;
    for (float &c : ctl) c = 0;
    rmsLow = rmsHigh = powIn = powOut = gain = attLen = relLen = thr = 0;
    coefS = coefA = gainMax = modeRamp = modeTarget = modeStep = fbLevel = fbEnv = 0;
    fbDly = fbDlyTarget = fbFrac = 0;
    speed = holdLen = holdCnt = thrHoldLen = thrHoldCnt = fiWr = fiRd = fiLen = 0;
    attRingIdx = 0; above = false;
    lim.init(rate);
    lim.set(0, 1.0f); lim.set(1, 1.0f); lim.set(2, 1.0f);
    reset();
}

void Maxz::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    lim.prepare(rate);
    reset();
}

void Maxz::reset() {
    above = false;
    gain = 1.0f;
    powIn = powOut = 0;
    modeRamp = 0; fbEnv = 0; fbDly = 0;
    attRingIdx = 0; thrHoldCnt = 0; fiWr = 0;
    thrHoldLen = (int)std::lround((float)(sr * kThrHoldSec));
    holdCnt = 0;
    modeStep = (float)(10.0 / sr);
    fiLen = (int)std::lround((float)(sr * kFiBufSec));
    fiRd = 0;
    // The original mallocs fresh buffers here (leaking the old ones); same contents.
    std::free(fiBufL); std::free(fiBufR);
    fiBufL = (float *)std::calloc(fiLen > 0 ? fiLen : 1, sizeof(float));
    fiBufR = (float *)std::calloc(fiLen > 0 ? fiLen : 1, sizeof(float));
    std::memset(attRing, 0, sizeof attRing);
    in[0] = in[1] = fi[0] = fi[1] = out[0] = out[1] = 0;
    for (int i = 0; i < NCTL; ++i) update(i);
    lim.reset();
}

void Maxz::updateTimes() {
    int s = tenths(ctl[MAXSPEED]);
    if (s > 3) s = 0;
    speed = s;
    float a, h, r;
    if ((unsigned)(s - 1) < 3u) a = h = r = kSpeedPreset[s - 1];
    else { a = ctl[ATTACK]; h = ctl[HOLD]; r = ctl[RELEASE]; }
    attLen = (float)(sr * (double)logSweep(a, ctl[ATTMIN], ctl[ATTMAX]));
    holdLen = (int)std::lround((float)(sr * (double)logSweep(h, ctl[HOLDMIN], ctl[HOLDMAX])));
    relLen = (float)(sr * (double)logSweep(r, ctl[RELMIN], ctl[RELMAX]));
}

void Maxz::update(int i) {
    dirty[i] = false;
    switch (i) {
    case FBFREQ:
        fbDlyTarget = 1.0 / (double)ctl[FBFREQ];
        if (fbDlyTarget > kFbDlyMax) fbDlyTarget = kFbDlyMax;
        break;
    case FBLEV: {
        float l = std::log10((float)std::fma((double)ctl[FBLEV], 9.0, 1.0));
        fbLevel = (float)((double)l * kFbLevScale);
        break;
    }
    case THRESHOLD: case THRMIN: case THRMAX:
        thr = (float)((double)dbRangeToLin(ctl[THRESHOLD], ctl[THRMIN], ctl[THRMAX]) * kThrScale);
        break;
    case ATTACK: case HOLD: case RELEASE: case MAXSPEED:
    case ATTMIN: case ATTMAX: case HOLDMIN: case HOLDMAX: case RELMIN: case RELMAX:
        updateTimes();
        break;
    case MAXMODE:
        modeTarget = tenths(ctl[MAXMODE]) != 0 ? 1.0f : 0.0f;
        break;
    case RMSLOW:   rmsLow = dbToLin(ctl[RMSLOW]); break;
    case RMSHIGH:  rmsHigh = dbToLin(ctl[RMSHIGH]); break;
    case RMSTIMES: coefS = std::exp((float)(-1.0 / (sr * (double)ctl[RMSTIMES]))); break;
    case RMSTIMEA: coefA = std::exp((float)(-1.0 / (sr * (double)ctl[RMSTIMEA]))); break;
    case AMPLIMIT: gainMax = dbToLin(ctl[AMPLIMIT]); break;
    case LIMATTACK:  lim.set(5, ctl[LIMATTACK]); break;
    case LIMRELEASE: lim.set(4, ctl[LIMRELEASE]); break;
    case LIMHOLD:    lim.set(3, ctl[LIMHOLD]); break;
    case GDLYSMPL:   gDelay = ((int)(ctl[GDLYSMPL] * 1000.0f)) & 0xff; break;
    case FDLYSMPL:   fiMinOff = (int)(std::trunc(ctl[FDLYSMPL] * 1000.0f) + 1.0f); break;
    default: break;   // GAINATT, RETTHR, RETHOLD, DLYSMPL are outputs
    }
}

void Maxz::process() {
    for (int i = 0; i < NCTL; ++i)
        if (dirty[i]) update(i);

    const float x0 = in[0], x1 = in[1];

    // FI side input goes into its delay line; input power detector
    fiBufL[fiWr] = fi[0];
    fiBufR[fiWr] = fi[1];
    float p = std::fma(x1, x1, x0 * x0);
    powIn = std::fma(powIn - p, coefS, p);
    fiWr = (fiWr + 1 == fiLen) ? 0 : fiWr + 1;
    const float rmsIn = std::sqrt(powIn);

    // threshold gate with a 30 ms hang
    bool idle;
    if (rmsIn > thr) {
        above = true; thrHoldCnt = 0; idle = false;
    } else if (above) {
        if (++thrHoldCnt == thrHoldLen) { above = false; idle = true; }
        else idle = false;
    } else {
        idle = true;
    }

    // gained signal and its power detector (gain of the previous sample)
    const float g0 = gain;
    const float yl = g0 * x0, yr = g0 * x1;
    float q = std::fma(yl, yl, yr * yr);
    powOut = std::fma(powOut - q, coefA, q);
    const float rmsOut = std::sqrt(powOut);

    if (idle && holdCnt == 0) {
        // below threshold: let the gain fall back to unity at the release rate
        if (g0 > 1.0f && rmsOut > rmsIn) {
            float ng = (float)((double)g0 + (1.0 - (double)(rmsOut / rmsIn)) / (double)relLen);
            gain = ng < 1.0f ? 1.0f : ng;
        }
        if (fbEnv > 0.0f) {
            fbEnv = fbEnv - fbEnv / relLen;
            if ((double)fbEnv < kFbEnvFloor) fbEnv = 0;
        }
    } else {
        bool setHold;
        if (rmsOut < rmsLow) {
            float ng = (float)(((double)(rmsLow / rmsOut) - 1.0) / (double)attLen + (double)g0);
            gain = ng;
            if (gainMax < ng) { gain = gainMax; setHold = !idle; }
            else setHold = false;
        } else {
            if (rmsOut > rmsHigh && g0 > 1.0f) {
                float ng = (float)((double)g0 + (1.0 - (double)(rmsOut / rmsHigh)) / (double)attLen);
                gain = ng < 1.0f ? 1.0f : ng;
            }
            setHold = !idle;
        }
        if (setHold) holdCnt = holdLen;
        if (fbEnv < 1.0f) {
            float ne = (float)((1.0 - (double)fbEnv) / (double)attLen + (double)fbEnv);
            fbEnv = ne > 1.0f ? 1.0f : ne;
        }
        if (idle && holdCnt != 0) --holdCnt;
    }

    // output peak limiter on the gained signal
    lim.in[0] = yl; lim.in[1] = yr;
    lim.process();

    // FI path: gliding delay, 4-point interpolation, added under the limiter output
    if (fbDly != fbDlyTarget) {
        if (fbDly > fbDlyTarget) { fbDly += -kFbGlide; if (fbDly < fbDlyTarget) fbDly = fbDlyTarget; }
        else                     { fbDly += kFbGlide;  if (fbDly > fbDlyTarget) fbDly = fbDlyTarget; }
        double x = sr * fbDly;
        int n = (int)(float)x;
        double fr = x - (double)n;
        int off = fiMinOff - n;
        if (off > 0) { fr = 0.0; off = 0; }
        fbFrac = fr;
        int r = fiWr + off;
        if (r < 0) r += fiLen;
        fiRd = r;
    }
    int r = fiRd;
    int j = (r == 0) ? fiLen : r;
    int j1 = j - 1;
    int j2 = (j1 == 0) ? fiLen : j1;
    int j3 = (j2 - 1 == 0) ? fiLen : j2 - 1;
    float fbGain = fbEnv * fbLevel;
    float t = (float)fbFrac;
    float il = interp4(fiBufL[r], fiBufL[j - 1], fiBufL[j2 - 1], fiBufL[j3 - 1], t);
    float ir = interp4(fiBufR[r], fiBufR[j - 1], fiBufR[j2 - 1], fiBufR[j3 - 1], t);
    fiRd = (r + 1 == fiLen) ? 0 : r + 1;
    out[0] = std::fma(il, fbGain, lim.out[0]);
    out[1] = std::fma(ir, fbGain, lim.out[1]);

    // GAINATT: undo the AGC (and limiter) gain unless the AGC is switched on
    float att = std::fmin((float)(1.0 / (lim.gainFac * (double)gain)), 1.0f);
    float v;
    if (modeRamp == modeTarget) {
        v = (modeRamp == 0.0f) ? att : 1.0f;
    } else {
        if (modeRamp > modeTarget) { modeRamp -= modeStep; if (modeRamp < modeTarget) modeRamp = modeTarget; }
        else                       { modeRamp = modeStep + modeRamp; if (modeRamp > modeTarget) modeRamp = modeTarget; }
        double m = (double)modeRamp, a = (double)att;
        v = (float)(std::fma(-m, a, a) + m);
    }
    attRing[attRingIdx] = v;
    ctl[GAINATT] = attRing[(attRingIdx - (gDelay + lim.delay)) & 0xff];
    attRingIdx = (attRingIdx + 1) & 0xff;
    ctl[RETTHR] = above ? 1.0f : 0.0f;
    ctl[RETHOLD] = holdCnt != 0 ? 1.0f : 0.0f;
    ctl[DLYSMPL] = lim.latency();
}

} // namespace sf
