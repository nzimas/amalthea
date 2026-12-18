# RECORDER

The RECORDER records the other appliances and external USB audio devices onto the SD card, then measures, masters, remixes and exports the takes. Takes are always recorded raw, as 32-bit float WAV at 44.1 kHz, so nothing clips before mastering. Mastering works afterwards, on a copy, and never changes the take.

There are two halves to it. Recording happens inside the appliance you are playing: **Shift + A** arms the recorder there, without leaving. Everything after that (listening, measuring, mastering, remixing, exporting, and the card itself) happens in the RECORDER appliance.

<img src="assets/screens/recorder.png" width="1024" height="768" alt="RECORDER: the takes on the SD card" loading="lazy">

## Opening and leaving

The RECORDER is on the first home page, the first icon of the bottom row. Select it and press **Enter**. It opens on TAKES, the list of takes in the session in use.

To leave, hold **FUNC** first, then also hold **Shift**. The reverse order is undo, described at the end. A prompt asks CANCEL / OK; OK then asks SAVE BEFORE EXIT?, NO / YES. YES saves the RECORDER session into its slot; NO leaves without saving. Either way the session in use stays loaded while you work in the other appliances, so they record into it.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In the RECORDER |
| --- | --- | --- |
| D-pad | Cross | Choose a take, a row or a tile; change a value |
| Start | Enter | Open, switch, render or export |
| Menu | Play | Listen, or stop |
| Select | Bank | Sessions; with Shift, the general settings |
| L1 | Shift | Hold for larger steps, the remix render, and USB DIRECT (Shift + A) |
| R1 | FUNC | Hold for undo and for leaving |
| R2 | Home | Back to TAKES |
| F1 / F2 | F1 / F2 | Move between a take's PROFILE, MASTER, MIX and EXPORT |
| A, B | A, B | Back to TAKES |
| Y | Y | A/B against the raw take on MASTER; "as recorded" on MIX |

"Hold" means 0.8 s. A held button acts once, and letting it go does not act again.

## Recording (Shift + A)

**Shift + A** arms the recorder in the TRACKER, FX RACK, LIFEBLOOD, GRANOLA, DRUMATIC, ARSONIST, PARLIAMENT and ATTIC, without leaving the appliance.

- A red frame surrounds the screen, dim while armed and solid while a take runs, with a pill at the bottom: ARMED, REC and the take's time, or TAIL. A `!` after the time marks a dropout.
- **Play** starts a take on the first sample of the transport start. Arming while the transport runs starts a take at once.
- After **Stop** the take runs on until the output stays below −90 dBFS for 1 s, so reverb and delay tails are kept, up to the TAIL limit (see the general settings). Play during the tail ends that take and starts the next. The recorder stays armed between takes.
- **Shift + A** again disarms it. A take in progress ends at once and is kept. Leaving the appliance, or going home, disarms it too.
- Takes go into the loaded RECORDER session or, with none loaded, into **RECORDINGS**.

Each appliance starts and ends a take its own way:

- The TRACKER, ARSONIST, PARLIAMENT and ATTIC start a take when their transport starts.
- FX RACK records by its own transport, or by the FM-1's MIDI transport while it sends clock.
- LIFEBLOOD, where Play is the bypass, follows the FM-1's transport while it sends clock. Without clock, arming starts the take at once and Shift + A ends it.
- GRANOLA starts a take when a track starts playing, and keeps the tail after the last one stops. DRUMATIC does the same with its rows.

What a take holds depends on the session's setting: MIX ONLY, or + STEMS (see Sessions below).

| Source | Mix | Stems (with + STEMS) |
| --- | --- | --- |
| TRACKER | The output, as heard | Each track holding notes, after its own effects and before the master effects |
| FX RACK | The rack output | Each channel, after its inserts |
| LIFEBLOOD | The network output | IN (dry) and OUT, each stereo |
| GRANOLA | The output, as heard | Each track with a sound, before LIFEBLOOD and the master effects |
| DRUMATIC | The output, as heard | Each row in use |
| ARSONIST | The output, as heard | Each of the eight members |
| PARLIAMENT | The output, as heard | Each seat in use |
| ATTIC | The output, as heard | None: ATTIC records its mix only |

The mix is the appliance's stereo mix. A track sent to other channels with its OUT (see [Speakers](manual.html#speakers) in the general manual) is still in it, because the recorder takes the mix before it is shared out over the outputs. It doesn't record each channel apart: record with + STEMS to keep the tracks separate.
| USB DIRECT | The device's channels summed | Each channel the device advertises |

### USB DIRECT

In the RECORDER itself, **Shift + A** records an external USB audio device as it is, with no appliance in front of it. The bottom USB-C port becomes a USB host, as it does for FX RACK. The header first says UNPLUG THE COMPUTER, THEN CONNECT THE DEVICE, then names the device and its channels.

The port only becomes a host when **USB AUDIO IN** is ON, and it is off by default. With it on, the port looked for USB gear every minute, and each look made the Bluetooth speakers drop sound. Off, the port stays a computer connection and the header stays at WAITING FOR THE USB DEVICE. So switch it on when you use USB gear: on the home screen, press Bank briefly to open SETTINGS, move to the USB tab with F1 / F2, and switch USB AUDIO IN ON with Enter (or right).

The take follows the device's MIDI transport while it sends clock; otherwise it starts on arming, and Shift + A ends it. USB DIRECT is refused while USB DRIVE is on, because the port can't be a drive and a host at once.

## Takes

The header shows the session (RECORDINGS or SESSION N) and the card. TAKES lists the session's takes, each with its number, source, length and `+N` for its stems. An orange mark is a dropout; DAMAGED is a take that did not finish.

| To | Do this |
| --- | --- |
| Choose a take | Up / down (left / right jump 8) |
| Listen / stop | Play |
| Open the take's workspace | Enter |
| Move between PROFILE, MASTER, MIX and EXPORT | F1 / F2 |
| Back to TAKES | A, B or Home |
| Sessions (64) | Bank |
| General settings | Shift + Bank |
| USB DIRECT | Shift + A |

While a take plays, moving to another take plays that one.

## The take's workspace

Enter on a take opens its workspace on PROFILE. **F1 / F2** move between its four pages.

### PROFILE

The first time, the take is measured in the background, which takes about 14 s for 5 minutes of audio. The result is kept beside the take in `profile.txt`, so it is measured only once.

The page shows:

- the integrated loudness in LUFS, against its target;
- the closest family of material, or NEUTRAL when none wins;
- the 31-band spectrum against the target curve, orange where it is over and blue where it is under;
- up to four one-word chips for what to fix (MUDDY, HARSH, DULL, BASS WIDE and others), or CLEAN.

**Enter** measures again. **Play** listens.

### MASTER

The mastering plan comes from the profile: every move rests on a measurement. Up / down move between the rows.

| Row | Does |
| --- | --- |
| TARGET | AUTO (from the evidence), STREAM (−14 LUFS) or LOUD (−10 LUFS), chosen with left / right. Each tile shows the loudness it actually reaches |
| WARM to BRIGHT | The character, left / right |
| Stages | SUB, MONO, EQ, MUD, DE-ESS, AIR, WIDTH, GLUE, CLIP, LIMIT. Left / right choose one, Enter switches it on or off. LIMIT stays on |
| MIX / REMIX | Which source to master. Shown only when a remix exists |
| MASTER | Enter renders `master-N.wav` (24-bit, TPDF dither) and `master-N.txt` with the settings used. Older masters are kept |

<img src="assets/screens/recorder-master.png" width="1024" height="768" alt="MASTER: the loudness, the AUTO, STREAM and LOUD targets, WARM to BRIGHT, ten stages and the MASTER button" loading="lazy">

The large number at the top is the loudness the settings on screen reach. It is dim until they are rendered and gold once they are. Rendering shows a large percentage; 5 minutes take about 46 s.

**Play** plays the master at its own level, rendering the settings first if needed. **Y** switches A/B with the raw take at the same point, brought to the master's loudness (at most +12 dB); the RAW / MASTER tiles show which is playing.

The loudness search keeps a floor on the peak-to-loudness ratio. In practice a dense take comes out quieter rather than crushed.

### MIX

The MIX page works on takes with stems. It has one strip per stem, TRACKER stems in their track's colour, each with a fader (−48 to +12 dB) and a pan bar. A dim knob means "as recorded".

- Left / right choose a strip, up / down the fader or the pan.
- **Enter** begins an edit: up / down move the value (Shift for larger steps). Enter again ends it.
- **Y** returns the fader or pan to as recorded.
- **Shift + Enter** renders `remix-N.wav`. **Play** listens to the latest remix.

The raw `mix.wav` never changes. TRACKER stems are taken before the master effects, so a remix of them has no sends or master effects.

### EXPORT

Up / down choose a row, left / right a tile.

- **What:** MASTER (the latest), MIX, REMIX (the latest) or STEMS.
- **Format:** 24-BIT with TPDF dither, or 16-BIT with TPDF dither and noise shaping.
- **EXPORT:** Enter writes the files into the take's `EXPORT/` folder, as `TAKE-NNN-<what>-<bits>.wav`. Existing files are never overwritten.

<img src="assets/screens/recorder-export.png" width="1024" height="768" alt="EXPORT: MASTER, MIX, REMIX or STEMS, 24-BIT or 16-BIT, and the EXPORT button" loading="lazy">

## Sessions (Bank)

**Bank** opens the 8 × 8 bank of 64 RECORDER sessions. The cross chooses a slot. Tap Bank to load it, hold Bank to save into it. **Enter** opens the slot's settings:

- **MIX ONLY / + STEMS:** what the next takes record. Left / right or Enter switch it.
- **LOAD** and **SAVE**, with Enter.

A session holds its settings; its takes stay on the card, in the session's own folder. Saving RECORDINGS into an empty slot moves its takes into that session. Saving into a slot that holds another session is refused, so nothing is overwritten.

The session in use stays loaded while you switch appliances, so they record into it. A restart begins with RECORDINGS.

## General settings (Shift + Bank)

Up / down choose a row.

- **USB DRIVE** (Enter): the SD card appears on a connected computer as an ordinary USB drive, with no driver needed, at about 30 MB/s. Eject it on the computer, or pull the cable, and the card comes back to the Brick by itself, with CARD BACK ON THE BRICK. Switching it off on the Brick works once the computer has let go of the card. While the card is on the computer, recording, FX RACK and LIFEBLOOD wait. USB DRIVE is refused while the recorder is armed.
- **TAIL:** the TAIL limit, 10, 30, 60 or 120 s (30 s to begin with), left / right.
- **CARD:** the card's state; Enter checks it again.

## The card

The card can be FAT32 or exFAT. It is mounted the first time the RECORDER opens or the recorder is armed. Every take is flushed when it ends, and its WAV sizes are rewritten every 5 s, so a power loss keeps everything up to that point.

```
AMALTHEA/RECORDER/<RECORDINGS or SESSION-NN>/TAKE-NNN/
  mix.wav, stem-NN-<name>.wav       the raw take
  profile.txt                       the measurements
  master-N.wav, master-N.txt        masters, with the settings they were made with
  remix-N.wav, remix-N.txt          remixes
  EXPORT/                           exported files
```

Stems are named by their source: `track-NN` (TRACKER, GRANOLA, ARSONIST), `row-NN` (DRUMATIC), `seat-NN` (PARLIAMENT), `channel-N` (FX RACK and USB DIRECT), and `in` and `out` (LIFEBLOOD).

A card from an earlier build keeps its takes: `AMALTHEA/STUDIO/` becomes `AMALTHEA/RECORDER/`, and `INBOX` becomes `RECORDINGS`, the first time the card is read.

## Undo and redo

The RECORDER remembers its last twenty changes to its settings: + STEMS, the TAIL limit, the mastering plan, the MIX faders and pans, and the EXPORT choices. Hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1** undoes the last change and **F2** redoes it. A popup names what came back. Files already written (takes, masters, remixes, exports) are not undone.
