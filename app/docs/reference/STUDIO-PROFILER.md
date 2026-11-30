# STUDIO profiler and auto-mastering: research notes (29 November 2026)

Each claim carries a tag:

- **[V]** checked against a primary source or the original code.
- **[S]** from a secondary source.
- **[H]** an engineering heuristic that still needs tuning on real recordings.
- **[U]** not verified.

Everything here is re-implemented from scratch. Of the code we can read for reference, libebur128, pyloudnorm and phaselimiter are MIT-licensed. Matchering and master_me are GPL-3.0, so they are read for their methods only and none of their code is copied.

## Prior art: what each system teaches us
- **Matchering** (GPL-3, [V]) matches a target track to a reference track:
  - It splits mid/side into 15 s pieces and level-matches using the RMS of the loudest pieces.
  - It averages a 4096-point FFT spectrum per channel, takes the ratio of reference to target, smooths that ratio with LOWESS (frac 0.0375) on a 4× log grid, and turns it into a roughly 4096-tap linear-phase FIR.
  - It then runs 4 passes of RMS correction.
  - Its "Hyrax" offline limiter keeps the most restrictive of three envelopes: a 1 ms zero-phase attack, a 1 ms hold, and a 3 s release.
  - Its weaknesses are the lessons for us:
    - It needs a reference track.
    - It measures RMS rather than LUFS, and sample peaks rather than true peaks.
    - Its EQ is uncapped.
    - It makes no decisions based on dynamics.
    - It limits to about 0 dBFS.
- **ffmpeg loudnorm** (LGPL, [V]) handles loudness only.
  - It applies a single linear gain when that is possible, and otherwise falls back to an AGC that pumps.
  - Defaults: I −24 LUFS, LRA 7 LU, TP −2 dBTP.
- **phaselimiter** (MIT, [S]) optimises its parameters by scoring a feature-vector distance to reference clouds. Its optimiser is too heavy for the Brick, but the distance-scoring idea is worth borrowing.
- **master_me** (GPL-3, [V]) suggests a useful chain order: high-pass, then tilt, then side EQ, then leveler, then M/S compression, then multiband, then limiter, then brickwall.
- **Ozone Master Assistant** ([S]) computes a similarity percentage to 10 genre curves and blends the curves by those percentages.
  - Loudness targets: −14, −12 or −11 LUFS.
  - Ceilings: −1.0 dB for streaming, −0.3 dB for CD.

## Academic anchors
- **Pestana, Ma, Reiss et al., AES 8960 (2013)** ([V]) analysed 772 number-one singles.
  - The long-term spectrum falls by about −5 dB/oct between 100 Hz and 4 kHz, gets steeper above that, and has a steep low-cut near 60 Hz.
  - Their normalisation, which we reuse:
    1. Scale the bins so they sum to 1.
    2. Build the CDF.
    3. Average across tracks.
    4. Difference the result.
  - Table 2 gives per-genre values, which seed the genre centroids:

| Genre | Centroid Hz | Spectral crest | Slope 100 Hz–10 kHz |
| --- | --- | --- | --- |
| Pop | 868 | 0.0158 | −0.943 |
| Rock | 858 | 0.0153 | −0.979 |
| Electronic | 845 | 0.0194 | −0.746 |
| Hip-hop | 662 | 0.0265 | −0.814 |
| Jazz | 785 | 0.0141 | −1.293 |
| Folk | 603 | 0.0191 | −1.182 |
| Disco | 963 | 0.0148 | −0.804 |
| R&B | 811 | 0.0149 | −1.034 |

  Only the differences in low-end extension between genres were statistically clean. The per-band curve values themselves sit on a companion website and were not retrieved ([U]).
- **Deruty & Tardieu (JAES 2014) and Deruty & Pachet (ISMIR 2015)** ([S]): the loudness war damaged micro-dynamics (peak-to-RMS) while LRA stayed roughly constant. **So the master must protect PLR and PSR rather than LRA.**
- **Hafezi & Reiss (JAES 2015)** ([S]) use masking-driven EQ. Applied to a stereo master, this becomes dynamic EQ on a band whose level varies a lot over time.
- **Ma, Reiss & Black (AES 2013)** ([S]) fit an IIR filter toward a target spectrum with Yule-Walker. The simpler equivalent for us is about 6 parametric bands fitted by least squares on a log grid.

## Measurements

### Loudness (ITU-R BS.1770-5 and EBU Tech 3342, [V])
- **K-weighting** uses analog-matched constants (as in libebur128), designed with K = tan(π f0/fs):
  - Shelf: f0 = 1681.974450955533, G = 3.999843853973347 dB, Q = 0.7071752369554196.
  - High-pass: f0 = 38.13547087602444, Q = 0.5003270373238773.
- Coefficients at 44.1 kHz:
  - Shelf: b = [1.53084123005035, −2.65097999515473, 1.16907907992159], a = [1, −1.66365511325602, 0.71259542807323].
  - High-pass: b = [1, −2, 1], a = [1, −1.98916967362980, 0.98919903578704].
- **Block loudness** = −0.691 + 10 log10(Σ zᵢ), with weight G = 1 for L and R.
- **Integrated loudness:**
  - 400 ms blocks with 75 % overlap.
  - Absolute gate at −70 LUFS, then a relative gate at −10 LU.
  - Partial blocks at the end are dropped.
- **Momentary** loudness uses a 400 ms window, **short-term** a 3 s window.
- **LRA:** compute short-term loudness at 10 Hz or faster, gate it at −70 LUFS absolute and −20 LU relative, then take the 95th percentile minus the 10th. It is not meaningful for material shorter than 1 minute.

### True peak (BS.1770-5 Annex 2, [V])
Oversample 4× with a 48-tap FIR made of 4 phases of 12 taps, then take the absolute value and convert to dBTP. The 12.04 dB pre-attenuation in the standard is not needed in float. For the final ceiling check, consider 8× oversampling, because the standard prefers an oversampled rate of at least 192 kHz.

| Tap | Phase 0 | Phase 1 | Phase 2 | Phase 3 |
| --- | --- | --- | --- | --- |
| 0 | 0.0017089843750 | −0.0291748046875 | −0.0189208984375 | −0.0083007812500 |
| 1 | 0.0109863281250 | 0.0292968750000 | 0.0330810546875 | 0.0148925781250 |
| 2 | −0.0196533203125 | −0.0517578125000 | −0.0582275390625 | −0.0266113281250 |
| 3 | 0.0332031250000 | 0.0891113281250 | 0.1015625000000 | 0.0476074218750 |
| 4 | −0.0594482421875 | −0.1665039062500 | −0.2003173828125 | −0.1022949218750 |
| 5 | 0.1373291015625 | 0.4650878906250 | 0.7797851562500 | 0.9721679687500 |
| 6 | 0.9721679687500 | 0.7797851562500 | 0.4650878906250 | 0.1373291015625 |
| 7 | −0.1022949218750 | −0.2003173828125 | −0.1665039062500 | −0.0594482421875 |
| 8 | 0.0476074218750 | 0.1015625000000 | 0.0891113281250 | 0.0332031250000 |
| 9 | −0.0266113281250 | −0.0582275390625 | −0.0517578125000 | −0.0196533203125 |
| 10 | 0.0148925781250 | 0.0330810546875 | 0.0292968750000 | 0.0109863281250 |
| 11 | −0.0083007812500 | −0.0189208984375 | −0.0291748046875 | 0.0017089843750 |

### Dynamics
- **Crest factor** (sample peak minus RMS, per channel).
- **PLR** = true peak − integrated loudness.
- **PSR** = true peak − short-term loudness, reported as its minimum and its 10th percentile.
- **Micro-dynamics:** the distribution of 50 ms RMS against 1 s RMS.
- Reference points ([S], Sound On Sound Dynameter review):
  - A typical modern track has PLR ≈ 9 and a minimum PSR ≈ 6.
  - At PLR ≈ 7 a master sounds feeble once streaming normalises it.
  - Below PSR 8, punch is lost.

### Spectrum
These come from one STFT pass (4096-point Hann, hop 1024) over the blocks that pass the loudness gate.
- **31 one-third-octave bands** from 20 Hz to 20 kHz, on Mid and on Side, normalised as Pestana does.
- **Centroid, 85 % rolloff, and tilt** (log-log slope between 100 Hz and 10 kHz).
- **Band ratios** relative to the total K-weighted energy:

| Band | Range |
| --- | --- |
| sub | 20–60 Hz |
| bass | 60–200 Hz |
| mud | 200–500 Hz |
| box | 500 Hz–1 kHz |
| presence | 2–5 kHz |
| harsh/sibilance | 5–9 kHz |
| air | 10–16 kHz |

- **Band variability over time:** the 95th percentile minus the median of short-term band energy. A band whose average is fine but which spikes gets dynamic EQ rather than static EQ ([H]).
- **Spectral flux** (half-wave rectified, on log magnitude).
- **Onset density** (peaks above a median threshold).
- **Tempo** from the autocorrelation of the flux, over 60–200 BPM ([H]).

### Stereo
- Pearson correlation per octave.
- Side/Mid energy ratio per band.
- Low-end checks below 120 Hz: correlation, the S/M ratio, and whether energy cancels when summed to mono.

### Hygiene
- DC offset.
- Clipping: runs of 3 or more samples at |x| ≥ 0.999.
- Noise floor: the 5th percentile of 50 ms RMS over non-silent audio.
- Silence at the start and end.
- Band-limit cliffs at the top of the spectrum.

## Loudness targets
- **Normalisation by service:**
  - Spotify −14 LUFS ([V]). Its advice is to peak at −1 dBTP, or −2 dBTP for masters louder than −14 LUFS.
  - YouTube, Tidal and Amazon around −14; Apple around −16; Deezer around −15 ([S]).
  - AES TD1004 recommends about −16 for streaming ([S]).
- **Ian Shepherd's guidance** ([V]): short-term loudness at the loudest moments no higher than −10 LUFS, and true peak at or below −1 dBTP, which works out to roughly −11 to −14 LUFS integrated.
- **What to avoid** ([V], iZotope's analysis of chart dance tracks): an average of −8.3 LUFS integrated, ranging from −6.2 to −11.3, with true peaks reaching +1.5 dBTP.
- **Proposed defaults** ([H]):

| Family | Integrated | Short-term max | PLR floor |
| --- | --- | --- | --- |
| Default | −12 LUFS | −10 LUFS | ≥ 9 dB |
| Dense electronic / hip-hop | −10 to −11 LUFS | −9 LUFS | ≥ 8 dB |
| Acoustic / jazz / folk | −14 to −16 LUFS | — | ≥ 12 dB |

  The ceiling is −1.0 dBTP, or −1.5 dBTP for masters louder than −12 LUFS. **The PLR floor and the gain-reduction cap take priority over the LUFS target.**

## Genre handling (evidence first) [H]
- **Feature vector:** tilt, sub/bass ratio, centroid, spectral crest, onset density, tempo, side/mid ratio, and with low weight the raw PLR/crest and LRA. Raw takes describe the arrangement rather than a mastering style, which is why the dynamics features count for little.
- **Families:**
  - DENSE (electronic / hip-hop): tilt around −0.75 to −0.8, strong sub.
  - POP/ROCK: tilt around −0.95.
  - ACOUSTIC (jazz / folk): tilt around −1.2 to −1.3, high crest and LRA.
  - SPARSE/AMBIENT.
  - The centroids are seeded from Pestana's Table 2 and refined on our own measured references.
- **Weights** are wₖ = softmax(−dₖ/T). The target curve, the loudness target, the PLR floor and the compression allowance are all weighted blends.
- If the largest weight is below 0.4, the profiler falls back to the neutral Pestana curve and −13 LUFS.
- A genre hint from the user only biases the starting weights.

## Not verified
- LANDR's method.
- The numeric per-band values of the Pestana curves.
- The full text of Ma et al.
- LRA ranges for genres other than electronic.
- Exciter parameter values.
- A primary source for "PLR ≥ 8".
- Everything tagged [H].
