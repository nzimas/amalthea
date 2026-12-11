// Shared helpers for the LOOP / SYNCLFO / FREELFO reference (SpaceFields 1.7.1).
// Our own code written from spec/loop.md, spec/synclfo.md, spec/freelfo.md. Everything is inline in
// namespace sf::lc so it can sit next to the other analysts' files. Compile with -ffp-contract=off:
// every fused operation of the original is an explicit std::fma / std::fmaf.
#pragma once
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace sf {
namespace lc {

// arm64 conversions / integer ops with the hardware's edge behaviour (no UB in C++).
inline int f2i(float x) {             // fcvtzs w, s : truncate, saturate, NaN -> 0
    if (x != x) return 0;
    if (x >= 2147483648.0f) return INT_MAX;
    if (x <= -2147483648.0f) return INT_MIN;
    return (int)x;
}
inline int d2i(double x) {            // fcvtzs w, d
    if (x != x) return 0;
    if (x >= 2147483648.0) return INT_MAX;
    if (x <= -2147483649.0) return INT_MIN;
    return (int)x;
}
inline long d2l(double x) {           // fcvtzs x, d
    if (x != x) return 0;
    if (x >= 9223372036854775808.0) return LONG_MAX;
    if (x <= -9223372036854775808.0) return LONG_MIN;
    return (long)x;
}
inline int f2iRound(float x) {        // fcvtas w, s : round half away from zero, saturate
    if (x != x) return 0;
    if (x >= 2147483648.0f) return INT_MAX;
    if (x <= -2147483648.0f) return INT_MIN;
    return (int)std::lround(x);
}
inline int sdiv(int a, int b) {       // sdiv w: x/0 = 0, INT_MIN/-1 = INT_MIN
    if (b == 0) return 0;
    if (a == INT_MIN && b == -1) return INT_MIN;
    return a / b;
}
inline int srem(int a, int b) { return (int)((unsigned)a - (unsigned)sdiv(a, b) * (unsigned)b); }
inline long sdivl(long a, long b) {
    if (b == 0) return 0;
    if (a == LONG_MIN && b == -1) return LONG_MIN;
    return a / b;
}

// Sample scale of the int16 wavetables: 0x38000100 = 2^-15 * (1 + 2^-15).
constexpr float kS16 = 0x1.0002p-15f;
inline float s16(const int16_t *d, long i) { return (float)(int)d[i] * kS16; }

// Apple libm entry points used by the binary.
inline float exp10f_(float x) {
#if defined(__APPLE__)
    return __exp10f(x);
#else
    return ::exp10f(x);
#endif
}
inline double exp10d(double x) {
#if defined(__APPLE__)
    return __exp10(x);
#else
    return ::exp10(x);
#endif
}

// 4-point "optimal 2x" 2nd-order interpolator (z-form), FUN_10000db00. p1 oldest .. p4 newest,
// result lies between p2 (t=0) and p3 (t=1).
inline float interpOpt2x(float p1, float p2, float p3, float p4, float t) {
    const double z = (double)(t + -0.5f);
    const double e1 = (double)(p3 + p2), e2 = (double)(p4 + p1);
    const double o1 = (double)(p3 - p2), o2 = (double)(p4 - p1);
    const double c2 = std::fma(e2, 0x1.b44c2ed58d615p-3, e1 * -0x1.b51feb59f1b40p-3);
    const double c1 = std::fma(o2, 0x1.fb78b0712f98cp-3, o1 * 0x1.0b87dd8b9185cp-2);
    const double c0 = std::fma(e2, 0x1.3a1c7c4198718p-4, e1 * 0x1.b181b3751e11ep-2);
    const double r = std::fma(std::fma(c2, z, c1), z, c0);
    return (float)r;
}

// 4-point quadratic used by SYNCLFO, FUN_10000dabc. p2 at t=0, p3 at t=1.
inline float interpQuad(float p1, float p2, float p3, float p4, float t) {
    const float a = p4 + p1;
    const float A = a - (p2 + p3);
    const float B = a + p2;
    const double dt = (double)t;
    double v = std::fma((double)A, dt, -(double)B);  // A*t - B (fnmsub)
    v = std::fma(v, 0.5, (double)p3 * 1.5);
    v = std::fma(v, dt, (double)p2);
    return (float)v;
}

// Cubic B-spline (smoothing, not interpolating) used by LOOP playback, FUN_10000dc4c.
inline float interpBSpline(float p1, float p2, float p3, float p4, float t) {
    const double k6 = 0x1.5555555555561p-3;   // "1/6" as stored in the binary
    const double k23 = 0x1.5555555555558p-1;  // "2/3"
    const double dt = (double)t;
    const double s = (double)(p3 + p1);
    double c3 = std::fma((double)(p4 - p1), k6, (double)(p2 - p3) * 0.5);
    double c2 = std::fma(s, 0.5, -(double)p2);  // s*0.5 - p2 (fnmsub)
    double v = std::fma(c3, dt, c2);
    v = std::fma(v, dt, (double)(p3 - p1) * 0.5);
    const double c0 = std::fma(s, k6, (double)p2 * k23);
    v = std::fma(v, dt, c0);
    return (float)v;
}

// (float)(int)p + 1, keep the low bit with the sign of the sum (adds/and/cneg), back to float.
inline float toggleParity(float p) {
    const int v = f2i(p) + 1;
    int r = v & 1;
    if (v < 0) r = -r;
    return (float)r;
}

}  // namespace lc
}  // namespace sf
