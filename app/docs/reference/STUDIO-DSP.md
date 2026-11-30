# STUDIO mastering DSP: research notes (29 November 2026)

Prior-art survey for the offline mastering chain. Everything here is re-implemented
from the equations. GPL code was read for ideas only and is never copied.
Tags: **[v]** checked against the primary source; **[m]** standard material that was not
re-checked against its source.

## EQ
- **All minimum-phase bands use the Cytomic/Simper linear-trapezoidal SVF** [v]. It stays well
  conditioned in float at low frequency, takes per-sample modulation (needed for dynamic EQ)
  and has the same magnitude response as an RBJ biquad.
  - `g=tan(pi fc/fs); k=1/Q; a1=1/(1+g(g+k)); a2=g a1; a3=g a2`
  - Tick: `v3=v0-ic2; v1=a1 ic1+a2 v3; v2=ic2+a2 ic1+a3 v3; ic1=2v1-ic1; ic2=2v2-ic2`
  - Output: `out=m0 v0+m1 v1+m2 v2`, with `A=10^(dB/40)`:
    - Bell: `k=1/(Q A)`, `m=(1, k(A²-1), 0)` [m]
    - Low shelf: `g/=√A`, `m=(1, k(A-1), A²-1)` [v]
    - High shelf: `g*=√A`, `m=(A², k(1-A)A, 1-A²)` [m]
  - Source: https://cytomic.com/files/dsp/SvfLinearTrapOptimised2.pdf
- **RBJ cookbook** (https://www.w3.org/TR/audio-eq-cookbook/) is the magnitude reference for unit tests.
- **Cramping above ~6 kHz** at 44.1 kHz. Either use Vicanek's matched biquads
  (https://www.vicanek.de/articles/BiquadFits.pdf; compute the coefficients in double), or run the
  air/shelf stage at 2x oversampling.
- **Direct-form biquads in float are poor below ~40 Hz.** Use the SVF, or TDF2 with double state.
- **Flush denormals to zero** with FPCR.FZ.
- **Tilt:** a complementary pair of shelves around a 650 Hz–1 kHz pivot, ±3 dB.
- **Linear-phase FFT EQ** only for broad static tilt and for M/S EQ. Anything narrow or below
  200 Hz stays minimum-phase, because pre-ringing smears kicks.
- **Dynamic EQ:** an SVF band-pass sidechain feeds the compressor gain computer, which drives the
  bell's A per sample. Range −6 to +3 dB.
- **M/S:** `M=(L+R)/2, S=(L-R)/2`. Side HPF 80–150 Hz (mono bass); Side high shelf +0.5 to +2 dB above 8 kHz.

## Compressor (Giannoulis, Massberg & Reiss, JAES 2012 [m]; matches Faust compressors.lib [v])
- **Soft-knee gain computer** (threshold T, ratio R, knee W):
  - below the knee: `y=x`
  - inside the knee: `y=x+(1/R-1)(x-T+W/2)²/(2W)`
  - above the knee: `y=T+(x-T)/R`
- **Detector:** smooth branching or smooth decoupled, running in the log domain on the gain
  reduction, after the gain computer. `α=exp(-1/(τ fs))`.
- **Program-dependent release:** fast (40–100 ms) and slow (0.5–2 s) detectors, taking the
  maximum gain reduction.
- **Sidechain:** HPF 60–150 Hz, 100% stereo link (max |L|,|R|).
- **Glue defaults:** 1.5–2:1, attack 10–30 ms, release 100–300 ms or auto, knee 6–10 dB,
  1–2 dB gain reduction. Make-up gain is matched by loudness.

## Multiband
- **LR4** = two cascaded Butterworth SVFs.
- In a tree split, each lower band also passes through the allpass of every higher crossover,
  so all band phases match. Test: the null against the allpass-passed input must be below −120 dB.
- **Crossovers:** 3 bands at ~120–200 Hz and 2–4 kHz.
- **Per band:** 1.5–3:1, at most 2–3 dB gain reduction. Low band: attack 30–50 ms, release
  200–400 ms. High bands: attack 5–15 ms, release 50–150 ms.

## True-peak limiter (core of "loud but clean")
1. **Sidechain:** 4x polyphase FIR (BS.1770 Annex 2: 48 taps, 12 per phase) and the maximum
   across phases and channels.
2. **Required gain:** `g_req=min(1, ceiling/peak)`.
3. **Lookahead:** sliding-window minimum over L samples, using a monotonic deque.
4. **Attack:** box average of length L, with the audio delayed by L. This guarantees no
   overshoot; two cascaded boxes give a near-Hann attack.
5. **Release:** dB-domain one-pole, 50–200 ms, or dual fast/slow taking the minimum.
6. **Correction:** measure the output's true peak and correct by a second pass or a 4x safety
   stage. Offline, iterate until within 0.1 dB of target.

- **Ideas worth taking:**
  - x42-dpl [v, GPL-3+, ideas only]: a second detector on the 500 Hz-lowpassed input, with
    slower smoothing, avoids bass distortion.
  - Matchering Hyrax [v, GPL-3, ideas only]: zero-phase (filtfilt) gain smoothing, which is
    only possible offline.
- **Soft clip before the limiter:** 4x oversampled, 1–2 dB maximum. More than that becomes grit.
- **Defaults:** lookahead 2–5 ms, ceiling −1.0 dBTP (internal target −1.1), peak gain reduction 2–5 dB.

## Clarity tools
- **Exciter:**
  1. HPF the sidechain at 3–6 kHz.
  2. Saturate it with Chebyshev T2/T3, oversampled 2–4x or with ADAA.
  3. HPF again.
  4. Mix in at 2–8%.
- **Transient shaper:** on Mid, `gain_dB=k(env_fast_dB-env_slow_dB)`.
  - Fast follower: 1/20 ms; slow follower: 20/200 ms.
  - At most +1 to +2 dB of attack emphasis, placed before the limiter.
- **Width:** M/S gain only, `S·(1+w)` with w from 0 to 0.3, plus an S HPF at 80–150 Hz.
  No Haas delays or decorrelators. Keep the 400 ms correlation above 0.
- **Mastering de-esser:** dynamic bell at 5–9 kHz, Q 1.5–3, on Mid.
  - Threshold relative to the full-band level.
  - Attack 1–5 ms, release 50–100 ms, at most 2–4 dB gain reduction.

## Output
- **DC/subsonic:** 2nd-order HPF at 20–30 Hz at the start. Re-check DC after the nonlinear stages.
- **24-bit export:** flat TPDF dither (sum of two uniform ±0.5 LSB values, xorshift per channel).
- **16-bit export:** TPDF with error-feedback noise shaping.
  - Lipshitz, 44.1 kHz: `2.033, -2.165, 1.959, -1.590, 0.6149`
  - f-weighted, 9 taps: `2.412, -3.370, 3.937, -4.174, 3.353, -2.205, 1.281, -0.569, 0.0847`
  - Source: SoX dither.c (LGPL-2.1+); the coefficient tables are taken as published data.
  - Clip after adding dither. Never shape a file that will be processed again.
- **Oversampling:** half-band FIR (linear phase) or a polyphase allpass IIR half-band
  (HIIR-style, cheaper). The true-peak meter uses the BS.1770 FIR.

## Recommended chain
0. Analysis
1. DC/subsonic HPF
2. Corrective EQ (≤ ±3 dB, broad)
3. De-ess / dynamic EQ
4. Glue compressor
5. 3-band LR4 multiband
6. Air / tilt EQ
7. Exciter / transients
8. M/S width and mono bass
9. Soft clip
10. True-peak limiter
11. Loudness loop (binary search on the limiter drive)
12. DC check, dither, quantise

Estimated cost offline on NEON: well under 1 ms of CPU per second of stereo audio.

## Not verified yet
- The full text of Giannoulis et al.
- The BS.1770 FIR coefficient table: now transcribed in STUDIO-PROFILER.md and checked against the ITU text.
- HIIR's rejection figures and licence.
- The bell and high-shelf SVF mix rows (unit-test them against RBJ).
