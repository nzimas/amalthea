# ORCHESTRA

Fourteenth appliance: a loop player for live performance. PARLIAMENT runs an engine in each seat, so its cost grows with every
seat. In ORCHESTRA a seat holds a recording of what an appliance played, streamed from SD card. Once recorded, the appliance
that made it costs nothing.

## Seats

ORCHESTRA opens on HALL, four seats, all empty, stopped. Each seat is a channel strip and holds one loop. Any seat takes a loop from
any appliance, and can be recorded again with another one.

| HALL | |
|---|---|
| cross, F1 / F2 | choose a seat |
| UP from first row | − and +: ENTER takes away last seat (asks, if it holds a loop) or adds one, up to 64 |
| ENTER | appliances; ENTER again opens one over the seat |
| PLAY | start or stop the seat's loop on the bar |
| SHIFT + PLAY | start or stop all of them |
| SHIFT + B | CLEAR the seat: its loop goes (KEEP / CLEAR). Undo brings it back |
| X held | draws how the seat's loop is played: DIRECTION, SPEED, WANDER, COPIES, GLITCH. MIX, STRETCH and the fades stay |
| B | the seat's settings: MIX, PLAY, WANDER, COPIES, GLITCH |
| Y | LIFEBLOOD over the seats |
| FUNC + bottom-middle | MIXER |
| bottom-middle | SNAPSHOTS |
| SHIFT + bottom-middle | SESSIONS; ENTER there: SESSION SETTINGS |

A loop is drawn as a ring with its own shape. The number is its bars, ticks are bars, the hand is where it plays. A ring that blinks waits
for its bar.

## Recording a loop

An open appliance keeps its own pages and gestures, as in a PARLIAMENT seat, at ORCHESTRA's tempo and key.

1. **FUNC + PLAY** raises LOOP RECORDER over the appliance.
2. LEFT / RIGHT halve and double bars, UP / DOWN one less or more. Up to 120 seconds.
3. **PLAY** starts the sequence on next bar and records it. A small ring in the corner counts bars; the appliance stays playable.
4. Recording ends with the last bar. The appliance stops, its seat plays the loop without a gap, and the small ring turns from red to
   green. PLAY then stops and starts the loop.
5. **BACK** returns to HALL with the loop in its seat. FUNC + PLAY records another take instead.

**Bars have as many steps as the sequence.** The recorder reads the sequence it is about to record (`orchestraMeasure`):

| One round of the sequence | Bars offered |
|---|---|
| 16 steps, or fits in 16 a whole number of times (8, 4), or no sequence | bars of 16 |
| 32, 48, 64... | bars of 16, as many as hold it whole; any number can be chosen |
| anything else (14, 12, 20, 24...) | bars of that many steps |
| under 8 (3, 5, 7) | two or four rounds a bar |
| ARSONIST in 7/8, 5/4... | bars of its metre |

CLOCK and DIRECTION count: 14 steps at 1/2 last 28 sixteenths, PING of 14 is 26 steps. TRACKER goes by its NOTE column, KNOSSOS by both sequencers together (up to 64 steps, else by the
first), HOLOS in GRANOLA keeps its own tempo. ATTIC, PLEXUS, UNIVERSE, SEANCE and GRANOLA's clouds have no one sequence: 16.
SEANCE starts from the section chosen, and the recorder offers as many bars as that section lasts ([SEANCE.md](SEANCE.md)).

Such a take ends between two of the session's bar lines, and the seat takes over there, without a gap. The loop then runs at its own
length against the others. Stopped and started again, it starts on the bar. The ring shows `3 x 14`. RANDOM, DRUNK, BELLS, GLITCH, OUTBURST and SLIP go by the loop's own bars and steps.

PLAY during a take drops it. BACK during a take leaves it running; it lands in its seat. Undo brings back the loop a take replaced.

ARSONIST's member has GENRE, STYLE and PART here, and X held draws from any of them, as in a PARLIAMENT seat (docs/ARSONIST.md).

PLAY alone plays the appliance without recording. Meanwhile the seat's own loop is silent, the others play on.

**Tails.** There is no overdub. Of what follows the last bar only the release of notes already played is kept, up to 20 seconds. It is laid
over the start of the loop, and is heard from second pass on; first pass is clean. A loop stopped at its end lets its tail ring.

- No note begins after the last bar: the appliance is let go 3 ms before it, since its own next downbeat can fall a few frames early.
- A note played by MIDI, or a sound that rises, ends the tail. Nothing of it is kept.
- A sound that does not die away (under 1 dB a second) is no tail: it crosses into the start of the loop in 50 ms, no louder there.

**Sends.** The seat takes over the appliance's DELAY and REVERB sends, as measured during the take. The loop itself is recorded dry of
them: no master reverb is ever in it. An appliance's own effects are in the loop.

**The master compressor** is in SETTINGS, COMP, off by default ([COMPRESSOR.md](COMPRESSOR.md)). It works on what is heard, and is never recorded in a loop.

**Root and scale** are free until first loop is recorded. They stay locked while any seat holds a loop.

**Tempo** is free, except while a take is recorded. Loops go on at the tempo they were recorded in; where that is not the session's, the seat shows it.
FIT, in a seat's PLAY tab, plays its loop at the session's tempo: stretched, or as a tape with STRETCH off. It stays on the session's beat when tempo moves again.
A snapshot with another tempo waits until a take is over.

## A seat's settings

B on a seat. SHIFT + F1 / F2 choose the tab, F1 / F2 the seat, UP / DOWN the setting, LEFT / RIGHT its value. X held draws the tab shown (not MIX, and
never STRETCH or the fades). A tab in use is underlined. The ring shows every playhead where it reads.

| MIX | |
|---|---|
| LEVEL, PAN, DELAY, REVERB, OUT | channel strip |

| PLAY | |
|---|---|
| DIRECTION | FORWARD, BACKWARD, PING-PONG, RANDOM (beats out of order), DRUNK (never more than two beats, or eighths in short loops, from its place) |
| SPEED | 1/8, 1/6, 1/4, 1/3, 1/2, 2/3, 3/4, X1, 4/3, 3/2, X2, X3, X4 of the loop's tempo |
| FIT | ON: at the session's tempo, whatever the loop's own is. The loop is then in memory, not streamed |
| STRETCH | ON: pitch stays. OFF: pitch follows speed, as on tape |
| FADE IN, FADE OUT | OFF to 60 s, as in GRANOLA: PLAY raises the loop, stop lowers it. Both begin on the bar. PLAY during FADE OUT brings it back up |

| WANDER | one playhead, leaving its path |
|---|---|
| BELLS | loop cut in SLICES; each round swaps neighbours, as bell ringers do, for eight rounds, then the same way home. First slice stays. SWAPS a round, HOLD rounds |
| CRAWL | a SLICE, repeated REPEATS times, then the next. PATH: FORWARD, 3 ON 1 BACK, 2 ON 1 BACK, RANDOM |
| WINDOW | a fragment of SIZE (a bar to 1/32) at PLACE, repeating. JUMP moves it |

| COPIES | more than one playhead |
|---|---|
| OUTBURST | playhead multiplies to HEADS (2 to 8) at the end of a bar, and the downbeat finds one again. SPREAD, CHANCE for each bar, LENGTH |
| SLIP | second playhead, one STEP further every so many bars, until both are together again. LEVEL |
| RELAY | for a moment the seat plays another SEAT's loop, from where that one is. CHANCE, LENGTH |
| HOCKET | HEADS (2 to 4) in different places, one heard at a time, passed from left to right each STEP. SPREAD |

| GLITCH | |
|---|---|
| INTENSITY | how much of a bar is disturbed. Downbeat stays clean up to 90% |
| COMPLEXITY | variety: even repeats first, then turns, near jumps, cuts of three, gaps, accelerating repeats, far jumps, crowds; and how soon the pattern changes |

They combine: GLITCH acts on what WANDER and DIRECTION do, COPIES follow. The loop's own time keeps running underneath, so everything stays on
the grid and switching it all off lands where the loop would be. Same seed, same path: a snapshot sounds as it did.

SPEED is heard at once, from a simple stretch made in a moment. SELEBI works behind it: REFINING counts up under the ring, and the better
version takes over in the same place. It is kept on the card, so it is made once. Turning SPEED further starts another one; back at a SPEED
already refined, it is there.

A loop stopped while its playheads are elsewhere closes in 5 ms, with its last quarter second in REVERB. Going FORWARD to its own end, at its own pitch,
it lets its tail ring.

## Clarity

SESSION SETTINGS, MIX: CLARITY, 0 (OFF) to 100, 60 at start. From what each loop was measured to hold, and only while several play:

- Low end belongs to the loop with most of it. The second keeps nearly all of its own (up to 2.5 dB less), others step back, up to 9 dB.
- Every loop but the fullest gives up to 4.5 dB around 300 Hz, more as more loops play.
- Sends into DELAY and REVERB lose their low end. Low end of the mix is mono.
- The whole is brought down slowly above −14 dBFS RMS, before the limiter has to act.

Changes are eased over a third of a second. A single loop is not touched.

## Snapshots, sessions, undo

64 SNAPSHOTS hold the whole machine: seats, loops, PLAY, strips, tempo, key, effects, LIFEBLOOD. Recalled on the bar. Loops present in both
play on undisturbed.

64 SESSIONS live on SD card beside their loops. A session is saved once every take is written. Loading never starts a seat. The + above the
slots gives a blank session. **Loops that no saved session names are deleted from the card next time ORCHESTRA is opened.** Nothing
is deleted if any session there cannot be read.

FUNC + F1 / F2 undo and redo, 20 steps, in HALL, in LIFEBLOOD and in an open appliance. HALL takes back only its own steps: an appliance's
wait until it is open again. PLAY is not a step.

## Files

`AMALTHEA/ORCHESTRA` on SD card, 44.1 kHz, 16-bit stereo:

- `LOOPS/<id>.wav`: loop with its tail laid over it, seamless in any sampler.
- `LOOPS/<id>-start.wav`: first pass, clean, then the tail.
- `LOOPS/<id>-sNNa.wav`: loop stretched to another SPEED. Deleted with its loop.
- `SESSIONS/slot-NN/`: `orchestra.txt` and LIFEBLOOD networks.

One minute of loop takes about 21 MB. Without a card, loops stay in memory (96 MB in all) and are written when a card appears; sessions need one.
`tools/backup_sessions.py` copies the sessions, not the loops.

## How it works

- `orchestra_dsp`: clock in whole frames. A bar is a whole number of frames, a loop a whole number of bars, and blocks are cut at the bar line. Loops
  start, stop and repeat on the frame and cannot drift apart.
- `orchestra_loops`: one stream a loop, a ring of three seconds kept full by a reader thread. The audio thread only copies. Loops are
  made ready before they are asked for, those of a snapshot waiting for its bar too. A take plays from memory until its file is ready.
- `orchestra_heads`: where each playhead reads, from time since the loop started and the seat's seed alone. Nothing is resampled while it plays. A jump crosses over
  in a few milliseconds.
- `orchestra_bank`: loops those playheads read are in memory (21 MB a minute; twice that at half speed), made by two threads: one for what is quick, a low-priority one for SELEBI. Some 96 MB of the device's
  memory are left alone: a loop that does not fit says TOO LONG and plays at its own speed. Seats that play straight still stream.
- `loop_stretch`: SELEBI (arXiv 2602.16421), a phase vocoder that shortens its windows around hits. Offline, both channels together, seamless.
- A loop stopped before its end closes in 10 ms on the bar, and its last quarter second goes into REVERB.
- The appliances are hosted by a hidden PARLIAMENT, one of each kind, found again as they were left. Only those open, or still ringing, are rendered.
- LIFEBLOOD has twelve inputs: seat 13 shares the first, and so on.
- Seats stay on their OUTs with LIFEBLOOD on. Seats that share an input and have different OUTs share what LIFEBLOOD processes, by how loud each goes in
  (docs/SPEAKERS.md).

## Tests

`tests/orchestra_tests.cpp`: a known sound recorded and compared frame by frame over every pass, stopped, started again; long tails; no note
begun after the last bar, with VAULT, DRUMATIC and TRACKER at tempos whose bars are no whole number of frames;
drones; 64 loops at once, in real time; snapshots, undo, sessions; card away and back; loops of VAULT, DRUMATIC and ARSONIST; every playhead mode at every SPEED, for clicks and level; fades; every screen. `orchestra_tests <part>` runs one part.

Run on a Mac. How many seats a Brick or its card can stream is not measured.
