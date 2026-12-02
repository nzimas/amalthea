# GRANOLA

The sixth appliance: six granular tracks with a tuned BODY, adapted (not ported) from the owner's
Granola synthesizer (macOS, Ableton Move and MPC One versions). Code: `src/granola*.{hpp,cpp}`,
tests: `tests/granola_tests.cpp`, CPU: `tools/benchmark_granola.cpp`.

## Why a new engine

Every earlier Granola uses SuperCollider's `GrainBuf` in one topology (`granola/Scripts/synthdefs.scd`).
Four things in it took the crispness away, and the new engine avoids each one:

| Earlier Granola | GRANOLA on the Brick |
| --- | --- |
| Per-grain pan was a `Rotate2` on the whole cloud, so every new grain swung the grains already sounding. | Each grain gets its own equal-power place when it starts and keeps it. |
| `Impulse` clock: grains at exact intervals (jitter and drift default to 0) gave a buzz at the grain rate and comb colouring. | Every onset is jittered by a third of the interval either way. |
| Cubic interpolation with no band-limiting: grains pitched up aliased. | Half- and quarter-rate copies (47-tap Kaiser low-pass) are made at load; a grain pitched up an octave or more reads the copy that keeps it under Nyquist. |
| Four fixed windows. | SHAPE morphs Hann → flat Tukey → struck (fast rise, exponential fall). |

Samples are converted to 44.1 kHz on load (48-tap Kaiser sinc), normalised to -1 dBFS peak, kept as
16-bit stereo, at most 40 seconds each (the app already holds ~560 MB of the Brick's 1 GB).

Beads (Mutable Instruments, MIT, released October 2026) is the reference for the grain discipline;
no code is copied from it.

## BODY

Six Karplus-Strong strings per track, excited by the cloud (high-passed at ~150 Hz): the root, fifth,
octave, the scale's third an octave up, the fifth above that and two octaves (`granolaBodyNotes`). A
string only rings at its own pitch, so BODY can never add a note outside the key. RING sets the decay
(0.6 to 12 s); the loop's low-pass is fixed. A soft clip in each loop keeps a loud cloud bounded. The
strings glide to a new key.

HARMONY scatters grains over consonant intervals only: octaves (most often), the fifth, and the fifth
below when the scale has a fourth.

## The key

One ROOT and SCALE per session (bottom-middle). The first sample loaded proposes it
(Krumhansl-Schmuckler on a peak chroma, 65 Hz to 2 kHz) when no key has been chosen. Other samples
are tuned to it by ear: TUNE (semitones) and FINE (cents) in TRACK SETTINGS. X never changes them.

## Controls

| Control | TRACK page |
| --- | --- |
| UP / DOWN | Choose a parameter |
| LEFT / RIGHT | Change it (SHIFT: x10). POSITION moves the playhead itself. |
| SHIFT on SPRAY / BODY / LEVEL | The cell becomes WIDTH / TONE / PAN (its name changes); LEFT / RIGHT change that |
| F1 / F2 | Previous / next track |
| PLAY | Start / stop this track (a triangle on its tab while it plays) |
| SHIFT + PLAY | Every track: stops them all if any plays, else starts them all |
| X held | A new cloud for this track (LEVEL, TUNE and FINE kept) |
| A | The LFO page (A again returns): LFOS and MATRIX tabs (F1 / F2), the die top right |
| A held | LFOs and routes off |
| B | TRACK SETTINGS: SAMPLE, TUNE, FINE, PAN, WIDTH, RING, FILTER (OFF, LOW PASS, HIGH PASS, BAND PASS, NOTCH), CUTOFF (20 Hz to 20 kHz), RESONANCE, DELAY and REVERB sends |
| Y | LIFEBLOOD over the six tracks |
| Bottom-middle | SNAPSHOTS: the cross picks a slot, a tap loads, a hold stores |
| SHIFT + bottom-middle | SESSIONS: a tap loads, a hold saves; ENTER opens the SESSION SETTINGS |
| FUNC then SHIFT | Leave, with the save prompt |

The banks work as in the TRACKER and LIFEBLOOD. SESSION SETTINGS has four tabs (F1 / F2): KEY
(ROOT, SCALE), DELAY (TIME, FEEDBACK, TONE, LEVEL), REVERB (DECAY, PREDELAY, WIDTH, LOW, HIGH,
LEVEL) and COMP (THRESHOLD, RATIO, ATTACK, RELEASE: the TRACKER's compressor, on the dry mix
before the DELAY and REVERB returns, as in the TRACKER; THRESHOLD 100 % barely touches it).

## Snapshots and sessions

A SNAPSHOT holds every track's sound: the ten parameters, the LFOs, TUNE, FINE, PAN, WIDTH, RING,
the filter and the sends. It does not hold the samples or the key. Recalling one moves the playheads to
their stored POSITION. 32 per session.

A SESSION (64 slots, `granola-session-slots/slot-NN.granola` beside the other banks, a text file)
holds the key, the master DELAY and REVERB, each track's sample (its path on the card) and sound,
the snapshots, and whether LIFEBLOOD is on. LIFEBLOOD's network, its snapshots and its settings are
saved beside it in `slot-NN.lifeblood` (LIFEBLOOD's own format). Loading a session loads its samples
one after another; a sample no longer on the card leaves its track empty and says so.

## DELAY and REVERB

The TRACKER's master delay and TAL reverb (`EffectBuses`). Each track sends to them after LEVEL and
PAN (DELAY 0 %, REVERB 25 % to start). The returns join the mix after LIFEBLOOD, so the network
processes the dry clouds and the spaces stay clean.

The picker (SAMPLE, ENTER): LEFT / RIGHT change shelf (each folder under `AMALTHEA/SAMPLES`), UP /
DOWN move through the samples (SHIFT: by five). The highlighted sample plays as soon as the cursor
rests on it. ENTER keeps it for the track, B or A (cancel) returns without changing it.

Y opens LIFEBLOOD with the six tracks as its inputs. Here it is a plug-in: no USB at all (no capture,
no FM1 clock, the bottom port left as it is), and no sessions of its own, since it is saved with the
GRANOLA session. Its controls apply on its pages; bottom-middle opens its SNAPSHOTS, SHIFT +
bottom-middle its SETTINGS (GENERAL, COMP, EQ). BACK (L2) returns to the field and then to the
track. Once opened, the network keeps processing the tracks until GRANOLA is left. LIFEBLOOD's PLAY
bypasses the network.

## Parameters

| Parameter | Range |
| --- | --- |
| POSITION | the playhead, 0 to 100 % of the sample |
| SCAN | the playhead's travel while playing: backwards x2 .. still .. forwards x2 |
| SIZE | grain length, 5 ms to 1 s |
| DENSITY | 1 to 120 grains a second |
| SPRAY | grain starts scattered up to 2 s around the playhead (the lit part of the waveform) |
| SHAPE | SMOOTH, ROUND, FLAT, STRUCK, SHARP |
| HARMONY | share of grains moved to a consonant interval |
| BODY | the strings' share of the sound |
| TONE (SHIFT on BODY) | below centre a resonant low-pass closes (16 kHz to 150 Hz), above it a high-pass opens (60 Hz to 6 kHz); the steps near the centre already count |
| PITCH | the grains' transposition, a semitone a click (SHIFT: an octave), -24 to +24, on top of TUNE and FINE |
| LEVEL | the track's level (SHIFT: PAN, the same as TRACK SETTINGS' PAN) |

Four LFOs per track, on the LFO page (A). The LFOS tab sets each one's SHAPE (OFF, SINE, TRIANGLE,
RAMP UP, RAMP DOWN, SQUARE, STEPS, DRIFT), RATE (0.03 to 4.5 Hz) and PHASE, with its picture and a
mark riding at its value now: UP / DOWN through the rows, LEFT / RIGHT change (SHIFT: further). The
MATRIX tab is a grid, destinations down, the four LFOs across: the cursor moves with the cross,
ENTER edits the cell (LEFT / RIGHT by 5, SHIFT by 25, -100 to +100), ENTER again stops. 100 moves a
destination half its travel each way; the cells of one destination add up. The destinations: the
cloud's parameters (POSITION, SCAN, SIZE, DENSITY, SPRAY, SHAPE, HARMONY, BODY, TONE), PAN, WIDTH,
CUTOFF, RESONANCE and the DELAY and REVERB sends; never LEVEL or PITCH. The die (UP from the first
row, then ENTER; or X held) rolls both tabs: two to four LFOs running, two to six routes, POSITION
at most 30. A bar an LFO moves shows a bright marker riding on it. Sessions from before the matrix
load with their two LFOs as LFO 1 and 2, each routed where it pointed.

## Not yet

- STUDIO recording of GRANOLA (Shift + A does nothing here yet).
