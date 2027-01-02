# PARLIAMENT (build 159; ATTIC seats build 170)

PARLIAMENT hosts the other appliances. It has eight **seats**. Each seat holds one track of the TRACKER, DRUMATIC,
GRANOLA or ARSONIST, or a whole ATTIC, PLEXUS, UNIVERSE, VAULT or FIREFLIES, worked with that appliance's own pages and gestures. PARLIAMENT owns the session around them:
tempo, key, master effects, LIFEBLOOD, snapshots and sessions. It is the ninth appliance, on the home screen's second
page, after DRUMATIC and ARSONIST.

## The chamber

- Eight seats in two rows of four. The cross or F1 / F2 chooses one.
- Each seat shows its appliance's mark and colour, its sound's name and kind, a play lamp and a level meter.
- The top of the screen shows the tempo, the key and four beat lamps.
- **ENTER on an empty seat** offers the appliances as big cards laid out like the home screen: three across, two rows
  a page, more pages as appliances are added (LEFT / RIGHT along, UP / DOWN a row, ENTER). A new track is drawn in
  the one chosen. Each card shows how many of that appliance's tracks are seated, out of how many it has (TRACKER 12,
  DRUMATIC 8, GRANOLA 6, ARSONIST 8, ATTIC 4, PLEXUS 2, UNIVERSE 2, VAULT 4, FIREFLIES 2). A full appliance says so.
- **ENTER on a seated seat** opens its track in its own appliance.
- **B** opens the seat's settings page in its appliance.
- **X held** draws the seat's track anew.
- **SHIFT + A held** draws the seat a new sequence and keeps its sound. **SHIFT + X held** draws a new sound and keeps
  its sequence:
  - TRACKER: the note column, or the instrument column.
  - DRUMATIC: the row's rhythm in its engine (its X held), or its sound varied sharply (its FUNC + X).
  - GRANOLA: SYNTH its line or its sound; HOLOS its SEQ or the rest of its rack; WEASEL its SEQUENCER or its other
    modules. LILLIPUT has no sequence: SHIFT + A held says NO SEQUENCE, SHIFT + X held draws a new patch.
  - ARSONIST: another part in the member's genre and style (drums: another pattern), or its sound.
  - VAULT: SHIFT + A held draws pitch, rhythm and modulation at once, as SHIFT + B held does inside the seat.
  - ATTIC: no sequence (SHIFT + A held says NO SEQUENCE); SHIFT + X held is a variation in its recipe. X held is a
    whole new patch.
  - UNIVERSE: X held is a whole new system, SHIFT + X held a variation in its recipe. Smaller systems than standing alone.
  - FIREFLIES: SHIFT + A held draws the rhythm, SHIFT + X held the colours. X held is a whole new system.
  - PLEXUS: no sequence either; X held is a whole new Game, SHIFT + X held a variation. Its loop goes on.
- A SHIFT + A tap still records (STUDIO).
- The MIXER's LEVEL is the seat's track's: it is applied in its engine with the track's own level, so it moves the
  track's DELAY and REVERB sends too (a LILLIPUT patch, which has no LEVEL on its page, is levelled here).
- **SHIFT + ENTER** asks EMPTY SEAT n? (KEEP / EMPTY). Emptying clears that track in its appliance.

What a new seat gets:

- TRACKER: the track's instrument drawn anew, then its notes (X held on the instrument column, then the note column).
- DRUMATIC: a random drum machine (any ENGINE of its eight; MORPHINE only with its waves on the card) and a whole row from any of its recipes.
- GRANOLA: a random source that needs no sample (SYNTH, LILLIPUT, WEASEL, HOLOS) and a whole patch. SOURCE can still be
  set to SAMPLE on the track's settings.
- ARSONIST: a member in MANUAL mode with ANY style, so the genre and style are picked quietly per draw. It gets a random
  instrument, its sound and a part.
- ATTIC: a whole patch from any recipe. PARLIAMENT hosts four ATTICs, each its own engine, in stereo (an ATTIC seat is
  never routed to an OUTBOX 8). Each seat's draws must fit 0.15 of the Brick's CPU at two channels (standalone ATTIC:
  0.55 at eight), so four ATTIC seats take at most 0.6. Opened, a seat shows ATTIC's CHAIN, MODULATORS and SETTINGS
  pages with all its gestures; its SNAPSHOTS and SESSIONS are PARLIAMENT's. PARLIAMENT's snapshots keep each ATTIC's
  machine in its own snapshot of the same number; a session folder keeps them as attic/slot-0N.attic.

## Transport: each seat plays alone

- **PLAY** starts or stops the seat chosen, or the open seat.
- **SHIFT + PLAY** starts every seated seat, or stops them all if any is playing.
- The first seat started starts the transport. All four engines' clocks start together, from the same block.
- A seat started while others play waits for the **next bar** (four beats at PARLIAMENT's tempo), then plays its
  sequence **from its first step**, in time with the others. While it waits, its lamp blinks gold with the beat, and
  its track is held in its engine (silent, not started). Every engine starts a released track exactly at the bar line:
  the TRACKER from its first row, DRUMATIC counting the row's steps from its own start, GRANOLA from its playhead
  (LILLIPUT and WEASEL from silence), ARSONIST from the riff's first step for that member (each member keeps its own
  place in the riff).
- A seat stopped lets its tail ring.
- An ARSONIST seat loops one part. Its SONG page is not used: the song belongs to ARSONIST's own sessions. **A** on
  the member's TRACK page opens its **LFOS** instead (A held switches them off and on); BACK returns to the member.

## A seat open

The seat's appliance draws its own pages, with these exceptions:

- **F1 / F2** (on the seat's main or settings page) move to the previous or next seated seat. In PLEXUS's,
  VAULT's and FIREFLIES' SETTINGS they change the tab.
- **BACK** (or HOME) on the main page returns to the chamber.
- **PLAY** is the seat's.
- **Y**, **FUNC + bottom-middle**, **bottom-middle** and **SHIFT + bottom-middle** are PARLIAMENT's: LIFEBLOOD, the
  MIXER, SNAPSHOTS and SESSIONS.
- The appliances' own performance modes are off: GRANOLA's PERF (B held) and DRUMATIC's PERFORMANCE (FUNC + B).
  LIFEBLOOD performs instead.
- An ARSONIST member in a seat, whatever its engine: its first panel starts with **GENRE**, **STYLE** and **PART**
  (UP / DOWN to choose, LEFT / RIGHT the next, its part drawn anew in it). A guitar's or bass's is RIFF, before the pedals.
  **X held** draws it anew from any genre, style and part, with a sound for it; **SHIFT + X held** new notes in its genre,
  style and part; **SHIFT + A held** another part in its genre and style (docs/ARSONIST.md, "GENRE, STYLE and PART of a member").
- A seat shows its own track alone, without the appliance's track numbers. GRANOLA's track tabs become one band with
  the seat's name, PLAY and meter. DRUMATIC's row plates become the seat's row, the width of the screen, with no + and
  no cables. ARSONIST's member number and the TRACKER's track badge are gone. The TRACKER seat's header says SEAT n.

## The session, everywhere

PARLIAMENT's TEMPO (40–290), ROOT and SCALE are written into every appliance it hosts:

- the TRACKER's session tempo and key; a new root transposes its notes, as in the TRACKER;
- DRUMATIC's tempo and key;
- GRANOLA's key, with SYNTH lines rendered again in it, and the tempo its SYNTH players follow;
- ARSONIST's key and its part's tempo.

The master DELAY, REVERB and COMPRESSOR are PARLIAMENT's, with the same curves as GRANOLA's. The COMPRESSOR
is off by default and has profiles ([COMPRESSOR.md](COMPRESSOR.md)). Each seat's own DELAY
and REVERB sends feed them. The mix ends in a limiter at -1 dBFS.

## Pages

- **Y: LIFEBLOOD** over the eight seats. Each seat is an input, entering after its level and bar gate. It stays on its OUT. BACK,
  HOME or F1 on the field returns to the chamber. **PLAY is BYPASS** there, as in every LIFEBLOOD: buttons do what
  the page shown gives them. On, once Y is pressed, until PARLIAMENT is left. Tempo-synced
  effects follow PARLIAMENT's tempo.
- **FUNC + bottom-middle: MIXER.** A fader per seat in its appliance's colour. LEFT / RIGHT (or F1 / F2) choose the
  seat, UP / DOWN move its fader (SHIFT: 10% steps). No MUTE, no SOLO, no EDIT (owner, build 165); sessions saved
  with a seat muted or soloed load with every seat heard.
  At the foot of each strip is its OUT (build 189), the channels the seat plays on, in the channel's colour. ENTER takes
  the next OUT and SHIFT + ENTER the one before (docs/SPEAKERS.md). Seat levels are restored on load again: from
  build 165 to 188 a misplaced comment had lost them.
- **Snapshots on the bar** (build 165): a tap while seats play cues the snapshot (its tile blinks); it is recalled
  0.12 s before the next bar line (`parliamentTick`, from the main loop). Seats it starts wait in the audio for the bar
  line, as any seat started. Seats it stops (`leaving`) stay playing in their engines until that bar line
  (`leaveBar`); `ParliamentAudio` holds them from the bar's sample, and their notes ring (ARSONIST lets go, never cuts).
  Stopped meanwhile, the cue is dropped.
- **Bottom-middle: SNAPSHOTS** (64). Hold stores, tap recalls. A snapshot holds the whole machine:
  - the seats, the tempo, the key, the master effects and LIFEBLOOD's network;
  - each appliance's own snapshot of the same number: the TRACKER's pattern, GRANOLA's and DRUMATIC's snapshots, and
    a copy of ARSONIST.
  - every seat's PLAY: recall plays exactly the seats that played when it was stored and stops the rest (a seat that
    starts joins on the next bar, from its first step).
- **SHIFT + bottom-middle: SESSIONS** (64). Tap loads, hold saves.
  - The + above the slots gives a blank session.
  - ENTER opens SESSION SETTINGS: TEMPO (TEMPO, ROOT, SCALE), DELAY, REVERB, COMP and SPEAKERS (build 189,
    docs/SPEAKERS.md). F1 / F2 change the tab.
- **Exit** with FUNC then SHIFT, as everywhere: EXIT PARLIAMENT? then SAVE BEFORE EXIT?. Entered again, it starts
  blank.

## Files

`parliament-session-slots/slot-NN/` holds one session:

- `parliament.txt`: the seats, the session settings and the snapshots' PARLIAMENT parts;
- `granola/`, `drumatic/` and `arsonist/`: each appliance's own session, as it writes it (slot 1 of its folder);
- `tracker-slots/slot-01.amalthea`: the TRACKER's bank;
- `lifeblood.amalthea` and `lifeblood-snapshot-N.amalthea`: LIFEBLOOD's network and the snapshots' networks.

`parliament.txt` is written last, so a slot shows only once it is whole. `tools/backup_sessions.py` backs up the
whole folder, and ARSONIST's too.

`appliances.amalthea` (written by the installer) lists the appliances installed. PARLIAMENT came after build 158's
installer, so a file that does not name it still shows it. A file with the line `!parliament` hides it.

## Inside

- The main loop keeps one engine of each appliance. While PARLIAMENT is open, GRANOLA, DRUMATIC and ARSONIST work as
  "hosted": their sample, synth and rack jobs run, while their sessions, OUTBOX 8 and LIFEBLOOD stay off.
- `ParliamentAudio` (`parliament_dsp.cpp`) renders every engine's lanes each block, through `FxTrackSource::tracks()`
  and `sends()`, and picks each seat's lane. It then applies:
  - the seat's level, with the gain that matches its own appliance's mix (TRACKER 1, DRUMATIC and GRANOLA .7,
    ARSONIST .58);
  - the bar gate, with 128-frame ramps.
- ARSONIST got a hosted mode for this: its members' lanes and sends, without its master.
- `parliamentSync` (`parliament.cpp`) writes the session and each seat's playing state (every seated seat heard) into the
  appliances after every action. A hosted DRUMATIC row that FOLLOWs or LINKs a row not seated is pointed at a seated
  row, or draws a pattern of its own.
- The recorder (SHIFT + A) records PARLIAMENT's mix and a stem per seat (`seat-NN`).
