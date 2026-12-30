# Amalthea STUDIO — design specification (draft, 29 November 2026)

STUDIO is the fourth appliance: a recorder for the other appliances and for external
USB audio devices, plus an evidence-based mastering stage. Like everything else in
the firmware, every algorithm is written for this firmware. No libraries or frameworks.

Status: all five phases are implemented: the recorder, TAKES, sessions and settings (build
61), USB DRIVE (62), the profiler (63), and mastering, MIX, EXPORT and USB DIRECT (64).
Calibrating the profiler's family targets against reference tracks is still to do.

## Decisions taken by the owner

- **Route A: recording happens where the music is.** The recorder runs underneath every
  appliance, inside the shared audio thread. The user arms it from Tracker,
  FX RACK, LIFEBLOOD or GRANOLA with **Shift + short A** and never has to leave the appliance.
  STUDIO is where takes are mixed, profiled, mastered and exported.
- **Raw takes.** Takes are always recorded live and stored unprocessed. Compression, EQ
  and limiting belong to the mastering stage only, never to the recording.
- **Stereo or stems.** The user chooses between a stereo take and a stereo take with
  per-channel stems. Stems are meant for later work in a DAW.
- **Sessions only.** There are no snapshots and no patterns.
- **Mastering is evidence-first.** The profiler measures the take. Genre is inferred
  from those measurements and only shapes the targets; it never overrides the evidence.
  The sound goal is clear, present and crisp, with solid loudness but no part in the
  loudness war.
- **File transfer by USB mass storage**, switched on in the STUDIO settings. Wi-Fi was
  rejected because it needs credentials. Bluetooth was rejected for speed (see below).

## Recording (Route A)

1. In Tracker, FX RACK, LIFEBLOOD or GRANOLA, Shift + short A arms the recorder. A red frame
   surrounds the screen (dim while armed, solid while a take runs), with a pill at the
   bottom centre: ARMED, REC and the take's time, or TAIL. Shift + A again disarms it, and
   a take in progress ends at once (the file is kept).
2. Play starts the take on the first sample of the transport start. Arming while the
   transport already runs starts the take at once.
3. Stop ends the transport. The take keeps running until the output stays below
   −90 dBFS for 1 s, so reverb and delay tails are kept, up to the TAIL LIMIT (STUDIO
   settings: 10, 30, 60 or 120 s; 30 s at start). Play during the tail ends that take
   and starts the next one. The recorder stays armed between takes.
4. The take is written into the loaded STUDIO session. With none loaded, it goes into the
   **RECORDINGS** session.
5. Leaving the appliance (FUNC then Shift, to the home screen) disarms the recorder.

The transport each appliance records by:

- **Tracker:** its Play/Stop.
- **FX RACK:** its own transport, or the FM1's MIDI transport while it sends clock.
- **LIFEBLOOD:** Play is its bypass, so it has no transport of its own. It follows the FM1's
  MIDI transport while the FM1 sends clock; without clock, arming starts the take at once
  and Shift + A ends it.
- **GRANOLA:** each track has its own Play, so the take starts when the first track starts
  (or at once if one already plays) and its tail begins when the last one stops.

**USB DIRECT** records an external USB audio device with no appliance in front of it.
In STUDIO, Shift + A arms it. The FX engine then runs as a plain pass-through (no effects,
full level), and the bottom port becomes a USB host as it does for FX RACK: unplug the
computer, then connect the device. The header shows the device and its channels. With
the MIX + STEMS setting, every channel the device advertises is recorded as its own stem.
The take follows the device's MIDI transport while it sends clock; otherwise it starts as
soon as the recorder is armed, and Shift + A ends it. USB DIRECT is refused while USB
DRIVE is on.

### What each source provides

| Source | Stereo take | Stems |
| --- | --- | --- |
| Tracker | Master output, as heard | Each track holding notes, after its own track effects and before master FX (silent while muted) |
| FX RACK | Rack output | 6 channels, after the inserts |
| LIFEBLOOD | Network output | IN (dry) and OUT, each stereo |
| GRANOLA | Its output, as heard (with LIFEBLOOD over the tracks when it is on) | Each track with a sample or a synth sound, after its fades, filter and pan and before LIFEBLOOD and the master DELAY, REVERB and COMP |
| USB DIRECT | Sum of the device channels | Each channel the device advertises (Bigorna: 6; JIANT: 8) |

### Real-time cost

The audio thread only copies each block into a lock-free ring buffer, sized for 2 s.
A separate writer thread converts the blocks and writes them to the card. If the ring
ever overflows, the take is marked **DROPOUT**, with the time it happened, rather than
stopping silently.

### Format and storage

- Raw takes are 32-bit float WAV at 44.1 kHz. Nothing can clip before mastering.
- Data rates: 353 KB/s for stereo, 176 KB/s per mono stem. Eight stems plus the mix
  come to about 1.75 MB/s, or 6.3 GB per hour.
- Storage is the SD card: device `mmcblk1p1`, FAT32, about 58 GB. At present Amalthea
  leaves it unmounted. STUDIO mounts it at `/mnt/SDCARD` and writes:

```
AMALTHEA/STUDIO/<session>/<take>/mix.wav
AMALTHEA/STUDIO/<session>/<take>/stem-01-<name>.wav ...
AMALTHEA/STUDIO/<session>/<take>/master-<n>.wav      (24-bit or 16-bit, dithered)
AMALTHEA/STUDIO/<session>/<take>/profile.txt         (human-readable measurements)
```

  FAT32's 4 GB limit allows about 3.3 hours per stereo file, and longer for each stem.
- Session files stay in the internal bank directory, next to the other banks. They are
  covered by `backup_sessions.py` and hold the take list, mix overrides and mastering
  settings. The audio files live on the card.

## STUDIO appliance pages

- **TAKES.** Lists the takes in the session: name, source, length, stems, a DROPOUT
  marker, and DAMAGED OR UNFINISHED for a take with no `take.txt` or `mix.wav`. Up/down
  select (left/right jump 8); Play auditions the selected take's mix and Play again stops
  it. The audition replaces the appliance audio while it plays.
- **MIX.** One vertical strip per stem, laid out like the FX RACK mixer but with no
  inserts. **Volume and pan overrides are off until the user enables them on a strip.**
  The overrides only apply when a new stereo mix is rendered from the stems. The raw
  `mix.wav` is never changed.
- **PROFILE.** The measurements, and the profile chosen from them (see Mastering).
- **MASTER.** The chain the profile proposes, with every move shown and adjustable.
  **RENDER** writes a new `master-<n>.wav` and never overwrites anything.
- **EXPORT.** Stereo master, stereo mix, or stems, as 24-bit or 16-bit.

## Controls

| Control | Action |
| --- | --- |
| Shift + short A (Tracker, FX RACK, LIFEBLOOD, GRANOLA; STUDIO with USB DIRECT) | Arm / disarm recording |
| Bottom-middle, short press | STUDIO sessions and their settings, in the Tracker/LIFEBLOOD bank style |
| Bottom-middle in the bank | Tap loads the selected slot; a 0.8 s hold saves into it |
| Enter in the bank | Session settings: RECORD (MIX ONLY / MIX + STEMS), LOAD, SAVE |
| Shift + bottom-middle | STUDIO general settings: USB DRIVE, TAIL LIMIT, STORAGE (Enter checks the card again) |
| R2 | Back to TAKES |
| FUNC then Shift | Exit, with the save prompt (as in the other appliances) |

Open points:

- **LIFEBLOOD.** Shift + A used to open LIFEBLOOD's session settings. It now arms the
  recorder; the settings open with Enter in the LIFEBLOOD session bank, as before.
  In Tracker, Shift + A used to do the same as A, so taking it cost nothing. The same holds
  in GRANOLA (build 117): Shift + A opened the LFO page, as A alone still does.

### Sessions and the card (phase 1)

- A session file (`studio-session-slots/slot-NN.amstudio`, text, `AMSTUDIO1`) holds the
  session settings: today, RECORD. Its takes are in the card folder `SESSION-NN`.
- Saving RECORDINGS into an empty slot renames the `RECORDINGS` folder to `SESSION-NN`: its
  takes become the session's. A slot holding another session, or a folder of takes, is
  refused, so nothing is overwritten or orphaned. Saving the loaded session over itself
  rewrites its settings.
- The STUDIO session in use survives leaving and re-entering appliances, so Tracker,
  FX RACK, LIFEBLOOD and GRANOLA record into it. A restart begins with RECORDINGS; nothing is
  recalled.
- The card is mounted (vfat, then exFAT; `noatime,nodev,nosuid`) the first time STUDIO
  opens or a recorder is armed. Every take is fsync'd when it ends, and WAV sizes are
  rewritten every 5 s during a take, so a power loss keeps everything up to that point.

## File transfer: USB DRIVE (phase 2, build 62)

The kernel has `CONFIG_USB_CONFIGFS_MASS_STORAGE=y` built in. At start, together with the USB
audio output and in the same single rebind, the app adds a removable mass storage function
(`mass_storage.0`) with no media. Measured on 29 November 2026: ADB, UAC2 audio and the drive
bind together, and the Mac lists all three. After a change to the set of functions, macOS asks
once to allow the accessory.

- **STUDIO settings › USB DRIVE (Enter),** or since build 279 SETTINGS on the home page, USB tab, USB DRIVE:
  1. The card is synced and unmounted on the Brick.
  2. `/dev/mmcblk1p1` becomes the drive's media.
  3. The computer mounts it as an ordinary drive (`TB_EN_64` here), with no driver.
  4. Takes are in `AMALTHEA/STUDIO/`.
- Reading from the Mac measured about 30 MB/s. A 5-minute stereo take copies in about 4 s.
- **The card comes back by itself** when the computer ejects it (Finder, `diskutil eject`)
  or the cable is pulled. The app polls the drive every 0.5 s and remounts the card.
- **USB DRIVE OFF on the Brick** works when the computer no longer has the card mounted.
  macOS locks the medium while it is mounted, so the Brick says EJECT THE DRIVE ON THE
  COMPUTER FIRST rather than pulling it away. Measured: a forced eject returns EBUSY; after
  a disconnect it succeeds.
- **While the card is on the computer:**
  - nothing mounts it on the Brick;
  - arming the recorder says the card is on the computer;
  - FX RACK and LIFEBLOOD stay closed, because they turn the bottom port into a USB host;
  - TAKES says where the card is.
- If the app restarts with the card still given to a computer, it carries on in USB DRIVE
  mode rather than mounting the card under the computer.
- Needs the bottom port in device mode with a computer connected (NO COMPUTER CONNECTED
  otherwise).

**Why not Bluetooth.** The kernel has Bluetooth (`CONFIG_BT=y`, a BlueDroid-style vendor
stack), but practical transfer rates are around 100–200 KB/s. A single 5-minute
stereo float take (about 106 MB) would take roughly 10–15 minutes. It also needs pairing
and an OBEX implementation on our side.

## Mastering

Research notes, sources and constants are in
[reference/STUDIO-PROFILER.md](reference/STUDIO-PROFILER.md) and
[reference/STUDIO-DSP.md](reference/STUDIO-DSP.md). All of it is processed offline, on
the recorded file. There is no live block budget, so lookahead, oversampling,
zero-phase smoothing and repeated passes are all available. The estimated cost is well
under 1 ms of CPU per second of audio.

### Principles

1. **Evidence first.** Every move is justified by a measurement. The PROFILE page lists
   each move alongside the evidence for it, for example `MUD +2.8 dB over target → −1.9 dB @ 310 Hz`.
2. **Genre is inferred, not asked.** The measured features place the take among four
   families: DENSE, POP/ROCK, ACOUSTIC and SPARSE. Each family gets a weight, and the
   targets are blends of the families in proportion to those weights. If no family wins
   clearly, a neutral target is used. The user can give a hint, which only biases the
   weights.
3. **Clarity before loudness.** The chain resolves harshness before it adds presence or
   air. It protects micro-dynamics: the PLR floor and the gain-reduction cap override the
   loudness target. If the floor binds, the master comes out quieter rather than crushed,
   and streaming normalisation will level it anyway.
4. **Every move is capped.** EQ moves are at most ±3 dB per band, and tilt at most
   ±1.5 dB/oct. Only 50–70 % of a measured deviation is corrected, and deviations under
   1 dB are ignored.
5. **The result is verified.** After rendering, the master is measured again. A move whose
   effect overshoots is scaled back and the render is repeated.

### Profile (first pass over the raw take)

The analysis is BS.1770-5 compliant. It measures:

- **Loudness:** integrated, short-term and momentary loudness; LRA; and true peak, measured with the
  ITU 48-tap 4× FIR and with 8× oversampling for the final check.
- **Dynamics:** PLR, PSR (minimum and 10th percentile), crest factor and micro-dynamics.
- **Spectrum:** a 31-band ⅓-octave long-term spectrum on Mid and Side, plus centroid, rolloff
  and tilt. Band ratios for sub, bass, mud, box, presence, harsh/sibilance and air, and how
  much each band varies over time.
- **Rhythm:** onset density, spectral flux and tempo.
- **Stereo:** correlation per octave, Side/Mid ratio, and mono safety below 120 Hz.
- **Hygiene:** DC offset, clipping runs, noise floor, silence at the start and end, and band limits.

### Screens (build 67 redesign)

The owner's rule: large type, visuals instead of text, one action per screen, no
instructions on screen. Measurement detail stays in `profile.txt` and `master-N.txt`.

- **TAKES:** five large rows (number, source, length, `+N` stems). A bar shows playback.
- **PROFILE:** one screen:
  - the integrated loudness in very large type, with a bar marking the target;
  - the closest family as one word (NEUTRAL when none wins), with a weight bar;
  - the 31-band spectrum as large bars (orange over target, blue under) against the gold target;
  - up to four one-word chips for what to fix (MUDDY, HARSH, DULL, BASS WIDE …), or CLEAN.
  
  Enter measures again.
- **MASTER:**
  - **Top:** the loudness the current settings reach. It is dim until those settings are
    rendered, then gold, with RAW / MASTER tiles that light while Y switches A/B.
  - **Target:** AUTO / STREAM / LOUD tiles, each showing the loudness it actually reaches.
  - **Play** plays the master at its own level. If the settings on screen have not been
    rendered, Play renders them first. **Y** switches to the raw take, brought to the
    master's loudness (at most +12 dB).
  - **Character:** a WARM–BRIGHT slider.
  - **Stages:** ten chips (SUB, MONO, EQ, MUD, DE-ESS, AIR, WIDTH, GLUE, CLIP, LIMIT), lit when on.
    Left/right choose a chip; Enter switches it. LIMIT stays on.
  - **Source:** MIX / REMIX, only when a remix exists.
  - **MASTER:** one large button. While rendering, the screen is a large percentage.
  
  Up/down move between these rows. The per-stage amount is no longer on screen: stages
  run as proposed.
- **MIX:** strips in the stem's colour (a Tracker track's own colour), each with a fader
  (−48 to +12 dB, unity marked) and a pan bar. A dim knob means "as recorded".
- **EXPORT:** what (MASTER, MIX, REMIX, STEMS) and format (24-BIT, 16-BIT) as tiles, and
  one large EXPORT button.
- **Messages** are status words only: ARMED, TAKE 3 SAVED, MASTER 2 READY, EXPORTED …

### The profiler as built (phase 3)

TAKES › Enter opens a take's PROFILE. The first time, the take is measured in the
background, with a progress bar. The result is written to `profile.txt` beside the take's
files, so later visits open at once. Enter on PROFILE measures the take again; A goes back;
Play still listens. Left/right (or F1/F2) switch between three tabs:

- **SUMMARY:** loudness, true peak, LRA (from 60 s), PLR, short-term maximum, minimum PSR,
  tempo, onsets per second, correlation and side level, and whether the low end is mono-safe.
  Below that: the four family weights, and the target the evidence implies (loudness, PLR
  floor and ceiling).
- **SPECTRUM:** 31 third-octave bars (measured), with gold marks for the blended family
  target. Bars more than 2 dB over target are orange, more than 2 dB under are blue. Also
  shown: tilt, centroid, 85 % rolloff, the band limit, and each named band's share.
- **FINDINGS:** every finding with its evidence, problems first (red), then those worth
  acting on (gold), then notes. Up/down scroll.

How it measures:

- **Two streaming passes; memory is bounded whatever the take's length.**
  - Pass 1 (time domain): K-weighting, 100 ms energies with the two BS.1770 gates,
    short-term loudness and LRA, the ITU 48-tap 4× true-peak filter, DC, clipping runs,
    silence and the noise floor.
  - Pass 2 (spectrum): a 4096-point STFT with hop 1024, Hann windows, and both channels in
    one complex FFT. Only frames inside gated loudness blocks count. It yields 31 bands for
    mid, side and total, correlation per octave, low-end checks, how much each named band
    varies (400 ms windows, p95 − median), and spectral flux.
- **Tempo** is the autocorrelation of onset strength, blurred and combed (each lag scored
  with its double), with a gentle preference for 120 BPM, then folded into 80–160 BPM when
  the other octave is nearly as strong. It needs at least 0.3 onsets per second; steady
  material (a drone, noise) reports none.
- **Speed:** 5 minutes of real Tracker output takes 0.7–0.9 s on the Mac. The Brick timing
  is recorded in the build entry.
- **Verified against signals with known answers** (tests/studio_profile_tests.cpp): a
  997 Hz sine at −20 dBFS reads −20.0 LUFS; an fs/4 sine at 45° (samples 3 dB under the peak)
  reads its true peak; white noise tilts +3 dB/oct and brown −3; mono reads correlation 1
  with no side, independent noise reads correlation 0 with side equal to mid; 120 BPM
  clicks read 120 (also with alternate accents); a drone has no tempo; clipping, DC and
  leading silence are found.
- **Command line:** `studio_profile TAKE-001/mix.wav` prints the same `profile.txt` and the
  time taken.

The family centroids, target curves and finding thresholds are starting points ([H]),
gathered in one block of `src/studio_profile.cpp`, until they are calibrated against
reference tracks the owner chooses.

### Chain and the evidence that drives each stage

Stages 2–8 only run when their evidence calls for them.

| # | Stage | When / how much |
| --- | --- | --- |
| 1 | DC and subsonic high-pass | Always at 5 Hz. A 25 Hz high-pass only if sub energy is more than 3 dB above target |
| 2 | Mono low end | Correlation below 120 Hz under 0.5, or S/M above −10 dB → Side high-pass at 100–150 Hz |
| 3 | Corrective EQ | Deviation from the blended target curve; about 6 fitted SVF bands, capped |
| 4 | Mud and box | Excess at 200–500 Hz or 500 Hz–1 kHz. A static cut, or a dynamic one if the band varies a lot over time |
| 5 | De-ess / harshness | 5–9 kHz above target, or its 95th percentile more than 6 dB over its median. Dynamic band, at most −4 dB |
| 6 | Presence and air | Only if those bands fall short and stage 5 is clean. Up to +2 dB; air preferably on Side above 8 kHz; an exciter (2–8 %) if the content above 10 kHz is missing |
| 7 | Width | Side/Mid under −15 dB with correlation above 0.9 → Side up to +1.5 dB above 300 Hz. Never below 150 Hz |
| 8 | Glue compression | LRA over about 10 LU and the take is not ACOUSTIC. 1.5–2:1, attack 20–30 ms, auto release, 1–2 dB of gain reduction |
| 9 | Soft clip (4× oversampled) | At most 1–2 dB of peak reduction, and only if the loudness target needs it |
| 10 | True-peak limiter | Look-ahead 2–5 ms with zero-phase gain smoothing and dual release. Ceiling −1.0 dBTP, or −1.5 dBTP above −12 LUFS |
| 11 | Loudness search | Binary search on the drive. It stops at the loudness target, the PLR floor, more than 3 dB peak or 1 dB average gain reduction, or a minimum PSR below 7–8, whichever comes first |
| 12 | Output | DC check. 24-bit export with TPDF dither; 16-bit export with TPDF dither and noise shaping |

### The chain as built (phase 4)

Each take has a workspace of four tabs: PROFILE, MASTER, MIX and EXPORT. F1/F2 move
between them, Enter on a take opens it, and A returns to TAKES. MASTER first needs the
profile; it measures the take if no profile exists, then proposes the plan.

- **Rows:**
  - **TARGET:** AUTO (the evidence), STREAMING −14 or LOUD −10. It shows the ceiling and the PLR floor.
  - **CHARACTER:** NEUTRAL, or WARMER / BRIGHTER up to ±2 dB/oct.
  - **SOURCE:** the take's mix or its latest remix.
  - **The ten stages,** each with ON/OFF (Enter), its amount relative to the proposal (left/right, 0–200 %) and the evidence behind it.
  - **RENDER.**
- **Rendering** runs in the background with progress:
  1. A stats pass sets the dynamic thresholds from the take.
  2. A shaping pass writes a temporary float file.
  3. The loudness search makes up to five quick passes through clip and limiter.
  4. The final pass writes `master-N.wav` (24-bit PCM, TPDF dither) and `master-N.txt`
     (every stage, the evidence, and what came out).
  
  Older masters are kept.
- **Play** plays the latest master. **Y** switches A/B against the raw take at the same
  position, both matched to the quieter of the two, so louder never wins by itself.
- **The stages:**
  1. Subsonic: always on; 5 Hz for DC, or 25 Hz against rumble.
  2. Mono low end: a side high-pass at 120/150 Hz.
  3. Corrective EQ: up to six Simper SVF bells (Q 1.4), each third octave used once, capped ±3 dB (+1.5 dB below 60 Hz). It never boosts into harshness or above a band limit.
  4. Dynamic mud: an SVF bell whose cut follows how far the band stands above the mid; threshold at the take's 80th percentile.
  5. De-esser: the same on the mid only, at the 85th percentile; fast attack.
  6. Air: a tanh exciter on content high-passed at 3.5 kHz, high-passed again, at 5 %; or a +1 dB side shelf above 8 kHz.
  7. Width: a side shelf above 300 Hz, +1.5 dB.
  8. Glue: a feed-forward soft-knee compressor (Giannoulis et al.); 1.8:1, 8 dB knee, 25 ms attack, 300 ms release, log-domain smoothing, 100 Hz sidechain high-pass, threshold at the take's 70th percentile.
  9. Soft clip: 2× oversampled with 31-tap half-bands; linear to 70 %, then a tanh knee up to ceiling +1.5 dB.
  10. Limiter: the ITU 4× sidechain, a 3 ms hold-and-box look-ahead (gain never above what the sample needs), and a 150 ms dB-domain release. It aims 0.1 dB under the ceiling, and a master whose measured true peak exceeds the ceiling is rendered again.
- **Measured:**
  - 5 minutes of Tracker demo at −5.9 LUFS / +2.6 dBTP → −11.2 LUFS / −1.6 dBTP, PLR 9.6. That's 5 s on the Mac; the Brick timing is in the build entry.
  - A quiet take (−24 LUFS) set to STREAMING → −14.0 LUFS with no limiting.
  - The tests also check sample-exact length, clicks kept on their exact sample, and the
    report agreeing with an independent measurement.

### MIX (phase 5)

One strip per stem. Each has VOL and PAN, shown as AS REC until you override them.
- **Controls:** left/right choose a strip, up/down choose the row, Enter edits (up/down
  change the value, Shift ×6), and Y returns the row to AS RECORDED.
- **Shift + Enter** renders `remix-N.wav` (32-bit float) and `remix-N.txt`. MASTER can
  take the latest remix as its source, and Play listens to it.
- **Pan** is a constant-power balance on the stereo stem.
- **Tracker stems** are taken before master effects, so a remix of them has no sends or
  master FX. The page says so.

### EXPORT (phase 5)

- **WHAT:** the latest master, the raw mix, the latest remix, or every stem.
- **FORMAT:** 24-bit with TPDF dither, or 16-bit with TPDF plus Lipshitz 5-tap noise
  shaping.
- Files go into the take's `EXPORT/` folder as `TAKE-NNN-<what>-<bits>.wav`. Existing
  files are never overwritten: a number is appended instead.

### Loudness targets (defaults, blended by family weight)

| Family | Integrated loudness | PLR floor |
| --- | --- | --- |
| Default / neutral | −12 LUFS (−13 when no family wins clearly) | 9 dB |
| DENSE | −10 to −11 LUFS | 8 dB |
| ACOUSTIC | −14 to −16 LUFS | 12 dB |

The maximum short-term loudness is about −10 LUFS. The chart-dance average of −8.3 LUFS
represents the loudness war, which these targets deliberately stay away from.


### Calibration before release

The target curves and family centroids start from Pestana's measurements of commercial
recordings. Every value marked [H] in the research notes is a heuristic. All of these are
tuned against reference tracks chosen by the owner and against real Brick takes, and the
tuning is recorded here.
