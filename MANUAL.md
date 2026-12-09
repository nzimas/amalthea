# Amalthea manual

Build 166. Everything the TRIMUI Brick does under Amalthea. To install, see [the installation guide](README.md#installing).

## The Brick under Amalthea

### Buttons

Amalthea names the Brick's buttons by what they do. The same names are used throughout this manual.

| Button | Name in this manual | General use |
| --- | --- | --- |
| D-pad | Cross | Move the cursor; change values while editing |
| Bottom-right (Start) | Enter | Open; begin an edit; press again to commit |
| Bottom-left (Menu) | Play | Play / stop |
| Bottom-middle (Select) | Bank | Patterns, sessions, snapshots |
| L1 | Shift | Hold for the alternative function |
| R1 | FUNC | Hold for the second alternative function |
| L2 | Back | Previous page in your navigation history |
| R2 | Home | The main page of the current appliance |
| F1 / F2 (below the screen) | F1 / F2 | Previous / next track, row, page or tab (lit dim blue in the Tracker) |
| X | X | Draw at random: tap for options, hold 0.8 s to draw |
| Y, A, B | Y, A, B | Page shortcuts; in DRUMATIC's PERFORMANCE they are played (below) |
| Shift, then FUNC, held | Undo | F1 undoes, F2 redoes (both lit green); see [Undo and redo](#undo-and-redo) |
| Power | Power | Held 0.8 s and released: the power-off prompt |
| Volume keys | Volume | Headphone/speaker volume, with an on-screen bar |

"Hold" means 0.8 s unless stated otherwise. A held button acts once; letting it go does not act again.

### Starting, leaving and switching off

Power on: after the boot logo, the home screen, **AMALTHEA STUDIO**, shows the appliances, six to a page in two
rows of three: **TRACKER**, **FX RACK** and **LIFEBLOOD**, then **RECORDER**, **HARVESTER** and **GRANOLA**. Below
them, on the second page, are **DRUMATIC**, **ARSONIST** and **PARLIAMENT**: press down from the bottom row to reach them. Left / right move within a
row, up / down between the rows (down from the last row returns to the first); **Enter** opens the selected one. The battery charge is shown top right (red at 15 % or less, a bolt while
charging). A short press of **Bank** opens the general settings (BRIGHTNESS, SCREEN OFF, POWER OFF, BLUETOOTH,
WI-FI, FIND UPDATE, and the installed build with its release date); Back, Home or Cancel return to the home screen.

**SCREEN OFF and POWER OFF** save the battery. Both count the minutes since the last button pressed. SCREEN OFF (5
to 60 minutes; 5 to begin with) turns the screen dark; the next press wakes it and does nothing else. POWER OFF (30
to 60 minutes) shuts the Brick down. Left / right change them five minutes at a time. SCREEN OFF can never be
longer than POWER OFF: raising it raises POWER OFF with it.

<img src="assets/screens/device-settings-power.png" width="1024" height="768" alt="DEVICE SETTINGS: BRIGHTNESS, SCREEN OFF, POWER OFF, BLUETOOTH, WI-FI and FIND UPDATE" loading="lazy">

With Wi-Fi joined, the home screen looks for a newer build once a start. If there is one, a dialog shows the
build you have and the new one, with its release date: **YES** downloads it and restarts Amalthea (your sessions
stay as they are), **NO** asks again at the next start. A build that needs a new system says to use the
installer instead.

Every appliance **starts blank and stopped**. Nothing is recalled automatically and nothing is saved behind your
back: you load and save sessions yourself, from the bank pages. Leaving the TRACKER, GRANOLA, DRUMATIC, ARSONIST or PARLIAMENT
and entering it again also starts blank: nothing of the last visit is kept. A blank TRACKER or DRUMATIC session starts
at a random tempo between 10 and 300 BPM, in a random root and scale; a blank GRANOLA session gets a random root and
scale (it has no tempo of its own); a blank ARSONIST session is one INTRO in a random style and key.

For a blank slate without leaving, the SESSIONS page of the TRACKER, GRANOLA, DRUMATIC, ARSONIST and PARLIAMENT has a **+** above the
slots. Up from the top row of slots reaches it; down, left or right goes back to the slots. **Enter** on + clears
the appliance to how it is after a restart: nothing playing, no session loaded, LIFEBLOOD blank. No session is
touched. While the cursor is on +, the save and load gestures do nothing.

To **leave an appliance**, hold **FUNC** first, then also hold **Shift**. (The reverse order does nothing.) A
prompt asks CANCEL / OK; OK asks SAVE BEFORE EXIT?, NO / YES. YES saves to the loaded session slot (or the
selected one) and returns home; NO discards the workspace and returns home.

To **switch off**, hold **Power** about a second and release it. POWER OFF? starts on NO; left/up selects YES,
right/down NO; a short press of Power confirms. The prompt warns when there are unsaved changes. A save already in
progress finishes before the Brick shuts down.

### Undo and redo

Every appliance, on every page, remembers its last **twenty** changes. Hold **Shift**, then also hold **FUNC**: F1
and F2 light green. **F1** undoes the last change, **F2** redoes it. Keep both held to step further back or forward.

- Anything that changes the sound or the music is a step: a random draw (hold X, and every other), a value changed,
  a note, a seat taken or emptied, a snapshot stored or recalled, a LIFEBLOOD network grown. A direction held on one
  value is a single step.
- A popup names what came back, with UNDO or REDO large beneath it. With nothing left it says NOTHING TO UNDO (or
  REDO).
- **Play** is never a step, and undo leaves what is playing as it is. The exception is a snapshot recalled: a
  snapshot is the whole machine, so undoing it brings back everything, what was playing included.
- A sound undone comes back as a snapshot brings it back: samples load again, synths are rendered again, racks
  rebuilt.
- The history belongs to the appliance you are in. Entering an appliance, loading a session or starting a blank
  one begins a new history. Saving and loading are not steps.
- The order matters: **Shift first, then FUNC** is undo. FUNC first, then Shift, is still the way out of the
  appliance.

<img src="assets/screens/granola-undo.png" width="1024" height="768" alt="GRANOLA with the UNDO popup: NEW CLOUD above a large UNDO" loading="lazy">

### Volume and output

The volume keys set the output level; a bar shows it for 1.5 s in every appliance. Output goes to the
headphone jack and the speaker as on the stock system, or to a Bluetooth speaker or headphones (see
[Bluetooth speakers and headphones](#bluetooth-speakers-and-headphones)): while one plays, the Brick's own speaker
and jack go quiet, and the volume keys set the Bluetooth level.

**USB audio out.** While the USB-C port is not hosting a USB device (that is, outside FX RACK, LIFEBLOOD's capture
and the RECORDER's USB DIRECT),
the Brick presents itself to a connected computer or phone as a class-compliant audio input, *Amalthea Audio*
(stereo, 44.1 kHz, 16-bit): record the instrument's mix with any audio software, no driver needed. It carries
the mix before the volume keys, like a line output.

## TRACKER

A twelve-track generative tracker. Each track is a pattern of up to 16 steps in six columns, each column with its
own length, clock and direction; each track has fifteen instrument slots, one synthesis engine each, and plays
through two insert effects and the master chain.

### The pattern page

The page shows the current track (its number large, top right, in the track's colour), 16 rows (or 8 larger
rows) and six columns of equal width:

| Column | Holds |
| --- | --- |
| NOTE | A pitch (in the session's scale), OFF or TIE; plus length, pan, volume and the sends, each with its own condition |
| INST | The instrument slot for that row (`--` follows the track's instrument) |
| MOD1 / MOD2 | A modifier: empty (`---`), OFFSET (`+02`), TRANSPOSE (`T+2`), RANDOM (`RND`), SHUFFLE (`SHF`), CHORD or ARP |
| FX1 / FX2 | An insert effect and its dry/wet mix, with a LENGTH in steps, RANDOM and their conditions |

| To | Do this |
| --- | --- |
| Move | Cross |
| Previous / next track | F1 / F2 (a full-screen banner names the track) |
| Edit a cell | Enter; left / right select a field of the tab, up / down change it; Enter commits, Back cancels |
| Browse the cell's tabs while editing | F1 / F2 (two tabs visible at a time) |
| Choose an effect while editing FX1 / FX2 | Up / down on EFFECT (a large name overlay appears); DRY/WET sets the mix |
| Choose the modifier while editing MOD1 / MOD2 | Up / down on TYPE: OFFSET, TRANSPOSE, RANDOM, SHUFFLE, CHORD, ARP or empty |
| Transpose the whole track an octave | Shift + up / down |
| Clear the whole track | Shift + B |
| ERASE mode | Shift + Enter; move anywhere, Enter clears the cell; Shift + Enter or Back leaves |
| Select several rows | FUNC + F1 / F2 (up / down from the cursor); Enter then edits all of them, ERASE clears them |
| Rotate the column one step | Shift + F1 / F2 (backward / forward; other columns stay) |
| Play / stop | Play |
| Track settings | B |
| Column settings | A |
| Arm / disarm the recorder | Shift + A (see [RECORDER](#recorder)) |
| LIFEBLOOD over the twelve tracks | Y (see below) |
| Master effects | Shift + Y |
| Dashboard | Shift + Back |
| Patterns / sessions / mixer | Bank / Shift + Bank / FUNC + Bank |

While you edit a NOTE, scrolling the note itself auditions it at once, also while stopped or on a muted track
(LENGTH, the other parameters and the conditions change silently); nothing is stored until Enter. **FUNC + short X** on INST plays the track's instrument on the scale's root, octave 4.

**NOTE tabs:** the note, LENGTH, PAN, VOLUME, the five sends (DELAY, REVERB, ABRASION, CORROSION, MODULATION) and
the three macro sends. Each tab holds its value and then its own CONDITION. One step below 0 a lock returns to the
track's own value (TRACK); up from TRACK starts at the track's value. Step volume is relative to the track fader. A
note's PAN, VOLUME and sends hold from its start until the next note plays, and track level and pan glide over
5 ms, so panning consecutive notes apart does not click.

**INST tabs:** the slot, then its CONDITION on a tab of its own.

**FX tabs:** EFFECT with its DRY/WET MIX (0 % dry, 100 % fully processed; a newly chosen effect starts at 50 %),
LENGTH (1–64 steps: the effect stays on its slot over the following rows, empty rows keep it running, a new effect
row replaces it) and RANDOM (YES / NO): with YES the effect takes a newly drawn set of its own parameters every time
the step plays, never the same draw twice in a row, while its mix stays as set; a small square marks the cell. Each
of the three is followed by a tab with its own CONDITION. Effects with memory (reverbs, delays, granular, resonators) ring out on their own when
they end or are replaced. No effect can feed itself into a runaway: every insert stays within reach of a fading
memory of its input, so tails always die away.

**Conditions** A:B make a parameter act on cycle A of every B cycles of its own column, from 1:1 to 8:8
(36 choices). Every parameter of a step has its own condition, independent of the others: a parameter whose
condition is not met that cycle plays as if unset (a lock takes the track's value, LENGTH is one step, RANDOM is
NO), and no note or effect plays when its own condition is not met. INST and each MOD cell keep one condition
each: INST chooses the slot or the track default; an inactive OFFSET adds nothing, and an inactive TRANSPOSE
leaves the transposition as it was on that cycle. Dialling a condition shows its value in the large overlay,
named after its parameter (`PAN CONDITION`, `FX 1 LENGTH CONDITION` ...).

**MOD.** MOD1 and MOD2 are two independent modifier columns, each with its own length, clock, direction and
conditions, and each holding every type. Every MOD cell starts empty; up / down on an empty cell makes an OFFSET.
The cell's tabs hold its values, and its CONDITION is always on the last tab:

| Type | Tabs before CONDITION |
| --- | --- |
| OFFSET | TYPE / SEMITONES / REPEATS |
| TRANSPOSE | TYPE / SEMITONES / REPEATS |
| RANDOM | TYPE; TARGETS |
| SHUFFLE | TYPE / RECIPE; RHYTHM; TONE; SENDS |
| CHORD | TYPE / FORM / DEGREE |
| ARP | TYPE / MODE / REPEATS; ARP; NOTES |

An **OFFSET** shifts only its own row's note. A **TRANSPOSE** shifts every note from its row to the end of the MOD
column's cycle, or until the next TRANSPOSE (`T+0` returns to the written notes); offsets are added on top, so
`+02` under `T+1` plays three semitones up. Each MOD cycle starts untransposed: a TRANSPOSE on step 1 transposes
the whole sequence, one on step 9 only what follows it, and a TRANSPOSE with condition 1:2 transposes every other
cycle while the others play as written. Sessions from before build 38 load their `+00` cells as empty.

**REPEATS** (1–16, on OFFSET, TRANSPOSE and ARP): the cell waits for its condition's occurrence, plays that many column
cycles in a row, then rests the condition's full count before the next group. On 1:3, REPEATS 2 plays two cycles
and rests three (on, on, off, off, off); on 2:3 it first waits one cycle. REPEATS 1 is the plain condition.

A **RANDOM** cell (`RND`) redraws parameters of its row's note each time it is applied. Its TARGETS tab chooses
them: ANY (the default: one of NOTE, LENGTH, PAN, VOLUME and the sends, drawn afresh each time) or up to three
named parameters, all redrawn each time. A random NOTE stays in the session's scale and root, within an octave of
the written note.

A **SHUFFLE** cell (`SHF`) breaks, shuffles and flams the NOTE column. With its condition met it holds from its row
to the end of the MOD column's cycle (a later SHUFFLE starts a new draw): on step 1 with 4:4 it makes a fill every
fourth cycle, on step 13 it breaks the last beat. Nothing is written into the steps.

- **RECIPE** sets how the steps are replayed: ANY (the default: a new one each time it starts, never the same twice
  running), AS WRITTEN, REPEAT (a window of 1, 2, 4 or 8 steps), HALF TIME, DOUBLE, REVERSE (windows of 4 or 8),
  CHOP (the beats swapped, the first in place), ROLL (as written, rolling ratchets) and TRADE (another track's
  rhythm, steps, lengths and locks, on this track's sound and notes).
- **RHYTHM**, **TONE** and **SENDS** hold depths, each OFF to 100 % in fives: how often and how far each step played
  is varied. RHYTHM: RATCHET (2 to 4 strikes in the step), FLAM (a soft grace strike 25 ms ahead), GAP (silent
  steps, never the first), LENGTH. TONE: NOTE (octave leaps and notes of the scale within a fifth), TONE (one of
  three variations of the step's sound), VOLUME (accents on the beat), PAN. SENDS: throws on DELAY, REVERB,
  ABRASION, CORROSION and MODULATION. A new cell starts with RATCHET 30 %, FLAM 20 % and VOLUME 30 %.
- Hold X on RECIPE or a depth draws it anew.

A **CHORD** cell plays its row's note as a triad of the session's scale, each note a voice of its own; the
quality (major, minor, diminished) is the scale's. **FORM**: TRIAD, INV 1, INV 2, OPEN, OPEN INV 1, OPEN INV 2,
SUS2, SUS4, FOURTHS, FIFTHS, POWER, CLUSTER, LOW ROOT. **DEGREE** (I–VII) builds it on that degree of the scale
above the note. SHUFFLE ratchets and flams strike the whole chord.

An **ARP** cell, its condition met, plays an arpeggio rooted on its row's note (or the track's last) for LENGTH
NOTE steps. A note written inside the span moves it, a note-off ends it. **MODE**: UP, DOWN, UP DOWN, DOWN UP, UP
DOWN + (the ends twice), RANDOM (never twice running), WALK, CONVERGE, DIVERGE, PINKY, THUMB, SKIP, STUTTER. The
**ARP** tab: RATE (1/4 to 4X notes a step), LENGTH (1–64 steps), RANGE (1–4 octaves), GATE. The **NOTES** tab:
FORM (the note alone or any chord form), DENSITY (the chance each note plays), OCT RND, BASS (every 2 to 8 notes
the lowest an octave down).

**Two MOD columns on one row:** their OFFSETs add up, as do their TRANSPOSEs, and both RANDOMs draw. A track plays
one CHORD, one SHUFFLE and one ARP at a time; when both columns start one, MOD2's wins.

### LIFEBLOOD (Y)

Y opens [LIFEBLOOD](#lifeblood) as a plug-in over the twelve tracks: each track is an input, numbered down the left
edge, and enters as the Tracker plays it (after its own FX, level and pan; silent while muted). Only tracks heard
are routed. The controls are LIFEBLOOD's own: X grows a network from the tracks that sound, A rewires, B starts
angiogenesis, and Play on its pages bypasses it.

Once Y is pressed, the tracks play through the network on every Tracker page until you leave the Tracker. Back (or
Home) returns from LIFEBLOOD's inner pages to the field, and from the field to the pattern; Y opens it again. On its
pages Bank opens LIFEBLOOD's snapshots, Shift + Bank its settings and FUNC + Bank the Tracker's mixer. It has no
sessions of its own.

The network's mix goes through the Tracker's master: the DELAY and REVERB returns, the master effects and the
limiter. Tempo-synced effects follow the Tracker's tempo. The recorder takes the mix as heard, with each track's
stem as it went into the network. Saving a Tracker session saves the network, its settings and its snapshots with
it; loading the session brings them back.

### Drawing at random

X is the generator, everywhere in the Tracker. A NOTE draw never writes TIE rows: a note that sustains gets
its LENGTH instead.

| To | Do this |
| --- | --- |
| Randomizer options for this column (MODE, DENSITY) | Tap X; tap again to return |
| Draw the column | Hold X |
| Draw NOTE with pan, volume, sends and a condition for each parameter | Shift + hold X on NOTE |
| New sound for the track's instrument (written on every INST row) | Hold X on INST; an overlay names it |
| Choose the family that new sound is drawn from (RECIPE) | Shift + Right on INST |
| Random instrument slots per step | Shift + hold X on INST |
| A variation of each row's instrument (pitch kept) | FUNC + hold X on INST |
| Draw the FX column: effects, mixes and their parameters | Hold X on FX1 / FX2 |
| The same, with positive trigger conditions | Shift + hold X on FX1 / FX2 |
| While editing a cell: new value for the selected field (value or condition) | Tap X (Enter keeps it) |
| While editing: that field over the whole column (rows that hold a note) | Shift + hold X |
| While editing an FX cell: new parameters / new effect | Hold X / Shift + hold X |

**MODE** is RANDOM (each generator places the events) or EUCLIDEAN (events spread as evenly as possible over the
column's steps, at a random rotation). **DENSITY** (left/right, Shift for ×10) is the exact share of active
steps that receive an event; 45 % to begin with. Both are remembered per track and column and saved with patterns.

**RECIPE** (Shift + Right on the INST column) lists the families of the track instrument's engine, with ANY first;
the family in use is marked. Up / Down move, Left / Right a page at a time, Enter picks, Back or Cancel close.
From then on, hold X on INST draws that instrument's new sounds from the chosen family only; ANY draws from all of
them. The choice belongs to the instrument on its engine, lasts while the Tracker is open and is not saved in
sessions.

The NOTE generator draws an idiom (ostinato, pedal point, drone, walk, lament, stab, call and answer, arpeggio,
spiral), a rhythm model (euclidean, metric, offbeat, cluster, scatter, anchored) and a register, always in the
session's root and scale. On a PERC track it writes a drum pattern on the kit's note map; on an FM DRUM track a
one-voice rhythm around the recipe's pitch. Each boot starts from fresh entropy: draws never repeat between
sessions.

### Track settings (B)

Up / down selects a row, left / right changes it, F1 / F2 switches tracks.

- **INSTRUMENT**: the track's default slot, 1–15.
- **LENGTH** 1–16 steps (shortening keeps the hidden notes).
- **CLOCK** 1/8, 1/4, 1/2, 1×, 2×, 4× of the session's sixteenth-note clock.
- **DIRECTION**: forward, reverse, ping-pong, pendulum, odd-even, rocking, cascade, pairs, blocks reverse, blocks
  retro, converge, diverge, double, stride, drunk, meander, shuffle, random, fragments.
- **VOLUME**, **PAN** and the sends in chain order: ABRASION, CORROSION, MODULATION, DELAY, REVERB.

### Column settings (A)

LENGTH, CLOCK and DIRECTION for the selected column. Each starts at TRACK (following the track); an explicit
value overrides it for that column only. Columns with the same length, rate and direction stay in step.

### Instruments

Each track has its own fifteen instrument slots, one engine each; editing a sound on one track never changes
another track.

**Row variations.** FUNC + hold X on INST gives every row that holds an instrument its own variation of that
instrument's sound: the same family, with its timbre, filter, envelopes and modulation and effect amounts redrawn
for that row. Pitch, tuning, detune, FM ratios, glide, pitch envelopes and modulation, drum tuning and the output
level never change, so the notes play exactly as written. A small square after the slot number marks a varied
row. With rows selected (FUNC + F1 / F2) only those rows vary; while editing an INST cell, only that row. A track
holds up to 16 distinct variations (later rows of a longer column reuse their instrument's). Undo restores; hold
X on INST draws a new sound and clears the column's variations; ERASE or another instrument clears a row's.
Variations are saved with sessions and patterns.

| Slot | Engine | Character |
| --- | --- | --- |
| 01 | VAP | Analogue-style voice: 18 families (sub pressure, EBM bass, acid wound, mourning pad, noise wall, impact ...) |
| 02 | PERC | Drum kits in five characters (EBM, industrial, rhythmic noise, ritual, broken) |
| 03 | CHIP | 12 families: crush bass, zap hit, LFSR storm, dead bell ... |
| 04 | FIBER | The Fiber firmware's engine: experimental, ambient and open patches |
| 05 | HIVE | Bigorna's seven-oscillator swarm |
| 06 | OP4 | Bigorna's four-operator, eight-algorithm FM |
| 07 | ANIMA | Six simulated fingers on band-limited tables, FM, grains, filters and a tuned resonator (32 families) |
| 08 | RUSSOLO | The five Noisferatu banks: generative buffers, noisy textures, bit-address modes, logic oscillators (45 families) |
| 09 | BAY AREA | Wavefold and FM voice through a low-pass gate, with resonators and reverb (24 families) |
| 10 | RESURGENT | A two-scene Surge-style synthesizer: three oscillators per scene, filters, 12 LFOs (32 families) |
| 11 | CALIGULA | Eight oscillators in four interacting pairs, hyper-LFO, modulated delays and feedback (24 families) |
| 12 | FM DRUM | The Digitone II's FM drum machine, with Bigorna's 27 drum recipes |
| 13 | OBRADOR | Tonitor's Oberheim-style polysynth voice: strings, brass, PWM pads, basses, sync leads, drones (20 families) |
| 14 | RINGS | Mutable Instruments Rings: six resonator models, struck or bowed, chords, the Disastrous Peace effects (26 families) |
| 15 | PLAITS | Mutable Instruments Plaits 1.2: all 24 models through its low-pass gate (47 families) |

A blank session starts every track on a drawn patch. [Engine details](app/docs/ENGINE-PORTS.md).

### Master effects (Shift + Y)

F1 / F2 chooses the module; up / down a parameter; left / right changes it (Shift for larger steps). The chain is
**ABRASION** (band-weighted drive, clipping, folding) → **CORROSION** (bit-depth and sample-rate reduction) →
**MODULATION** (flanger and eight-stage phaser) → **COMPRESSOR** → **DELAY** → **REVERB** → **OUTPUT** with a
stereo-linked limiter. Each track sends into each bus; every module has a mix. Values are shown in real units
(Hz, ms, dB, ratio, note divisions). Tails ring out after Stop.

A new session's DELAY and REVERB start gentle (since build 166): the REVERB's return at 35 with a decay of about
three seconds, the DELAY's mix at 45 with feedback at 40. A few percent of send is a touch of space, not a wash. A
session saved before keeps its own master settings: turn its REVERB and DELAY mixes down on this page if they drench
it.

### Mixer (FUNC + Bank)

Two pages of six channels (F1 / F2): level, meters, mute and solo. Enter begins and commits an edit; volume uses
up / down, mute and solo either axis. Several solos may be on; mute wins.

### Patterns and sessions

**Bank** opens the 8 × 4 bank of 32 patterns of the current session; **Shift + Bank** the 8 × 8 bank of 64
sessions.

| To | Do this |
| --- | --- |
| Select a slot | Cross |
| Load it | Tap Bank |
| Save into it | Hold Bank 0.8 s |
| Its settings: tempo, scale, root note, switch quantize | Enter (A returns) |
| A new, blank session (SESSIONS only) | Up from the top row to the **+** above the slots, then Enter |

Down from the bottom row still wraps to the top row. `+` in a slot marks a saved slot, `!` a damaged one; the loaded slot is filled blue. A pattern holds everything about the
twelve tracks; tempo, scale and root default to the session's. While playing, a pattern load waits (amber NEXT)
until the end of the current loop of the longest or shortest track (SWITCH QUANTIZE). In the settings, START puts
a value in edit mode, and the die beside SCALE / ROOT NOTE rolls a new pair from 38 scales. A session holds its
32 patterns, its working state and defaults, and LIFEBLOOD's network when it is on. Saving is atomic and checked; nothing is ever written except when you
save.

### Dashboard (Shift + Back)

Five tiles: TRACK, MIXER, MASTER FX, INSERT FX and DEVICE. INSERT FX lists the processors: switching one off
bypasses it on every track (without deleting it) and keeps it out of the draws. DEVICE has six rows (Up / Down):
BRIGHTNESS (Left / Right), SCREEN OFF and POWER OFF (Left / Right; see
[Starting, leaving and switching off](#starting-leaving-and-switching-off)), BLUETOOTH (Enter opens
[Bluetooth MIDI](#bluetooth-midi) and its speakers), WI-FI (Enter opens
[Wi-Fi](#wi-fi)) and FIND UPDATE (Enter looks for a newer build now: the row says LOOKING, then UP TO DATE,
or a newer build is offered with YES / NO; it needs Wi-Fi); its title line shows the installed build and its release date. All of these are device
preferences, kept apart from sessions.

## FX RACK

A twelve-slot effect rack for an M-VAVE FM-1. The Brick hosts the FM-1 over USB, takes its separate tracks and
runs each through two insert slots, every slot with its own 16-step sequencer of parameter locks.

### Connecting the FM-1

The Brick has one USB-C port. Open FX RACK first, with the computer (if any) still connected; the screen says
USB: UNPLUG LAPTOP. Unplug it: after three seconds the port switches to host mode and powers the FM-1. Connect
the FM-1 (after five seconds). To reconnect a computer, leave FX RACK first (FUNC then Shift). FX RACK and
LIFEBLOOD do not open while the RECORDER's USB DRIVE is on (USB DRIVE IS ON).

Each FM-1 firmware gives its own strips: Bigorna, Tonitor and Lilliput send six mono tracks, Norilsk three; a
firmware in stereo mode gives one stereo strip. MIDI clock from the FM-1 (Bigorna sends it) drives tempo and
transport; without it, the FX RACK session tempo and Play are used. The FM-1's audio is read through a 32-tap windowed-sinc
interpolator, flat to 18 kHz while it follows the FM-1's clock, and the output limiter looks 1.5 ms ahead and acts
only above −0.2 dBFS.

### The rack

| To | Do this |
| --- | --- |
| Choose a strip and its FX1, FX2, level or BYPASS | Cross |
| Open the slot's sequencer / edit the level / toggle bypass | Enter |
| New effect type with new parameters, this slot only | Hold X on FX1 / FX2 |
| Same effect, new parameters | Shift + hold X on FX1 / FX2 |
| Play / stop the internal transport | Play |
| Arm / disarm the recorder | Shift + A (see [RECORDER](#recorder)) |
| FX RACK sessions (64) | Bank |
| Back / rack | Back / Home |

BYPASS passes the strip dry, crossfaded over 10 ms; its sequencers keep running.

### Slot sequencer

Two rows of eight steps; the lit step follows playback.

| To | Do this |
| --- | --- |
| Parameter locks of a step | Enter on the step; up / down selects, left / right sets |
| Return a locked parameter to the default | Shift + left |
| Slot default parameters | B; F1 / F2 pages them |
| LENGTH, CLOCK, TEMPO, DIRECTION, SEQUENCER on/off | A |
| DENSITY and COMPLEXITY | Y (or tap X) |
| Generate triggers and locks | Hold X |

While the transport runs, a sequenced slot is heard only on triggered steps; empty steps pass dry. Stopped, or
with SEQUENCER OFF, it processes continuously. COMPLEXITY 0 gives every generated step the same random setting,
100 every step its own. TEMPO per slot follows the session, or 30–300 BPM; external clock overrides it.

## LIFEBLOOD

The FM-1's audio, through a generated network of the same effects, drawn as a living field: circular nodes,
vessels between them and corpuscles travelling along the flow. It starts with IN joined straight to OUT.

| Control | On the field | On a node's parameters |
| --- | --- | --- |
| X | Grow a new network from the session's CHARACTER | A new effect for this node |
| Y | New parameters for every node | New parameters for this node |
| A | Rewire: new vessels, same nodes and parameters | Back to the field |
| B | Start / stop angiogenesis | Back to the field |
| Cross | Nearest node in that direction | Up / down parameter, left / right value (Shift ×10) |
| F1 / F2 | Previous / next node in flow order | Previous / next page |
| Enter | Open the node | — |
| Play | Bypass: crossfade to the dry input and back | same |
| Bank / Shift + Bank | Snapshots (32) / sessions (64) | same |
| Shift + A | Arm / disarm the recorder (see [RECORDER](#recorder)) | same |

**Session settings** open with Enter in the session bank (Shift + Bank). They have three tabs, two shown at a time: GENERAL, COMP and EQ (F1 / F2 move between them; up /
down choose a row, left / right change it, Shift for coarse steps).

GENERAL: TEMPO (while the FM-1's clock is locked it shows `EXT` and the FM-1's tempo, and cannot be dialled); PATH,
ANY (the default: either path, at even odds, each time X grows a network), ABSTRACT (textures, spaces, colour) or
RHYTHMIC (cuts, gates, clockable textures, everything synced and at least 72 % wet); CHARACTER, the recipe within
the path (ANY; DRIFT, GRIT, SPACE, BLOOM; PULSE, CUT, GATE, MAYHEM, INDUSTRIAL); NODES, the largest network (3–7);
GROWTH, the angiogenesis rate (6–120 mutations a minute); MIX, the network's wet share (a new session starts at
50 %).

**Mastering.** COMP and EQ form a mastering stage on the whole output, after the network and its MIX and before the
output limiter: the 10-band EQ first, then the compressor, so the compressor reacts to the balance you hear. Both
are off by default (FM-1 firmwares usually have their own compressor). Each fades in and out over 20 ms; Play's
bypass keeps mastering on, so the comparison is fair. Sessions keep both; sessions from before build 56 load with
mastering off.

- **COMP:** COMPRESSOR on / off, PROFILE, THRESHOLD (−40 to 0 dB), RATIO (1.5:1 to 20:1), ATTACK (0.1–100 ms),
  RELEASE (20 ms – 2 s, or AUTO, program dependent), KNEE (0–24 dB), MAKEUP (AUTO or 0–24 dB), SC FILTER (a
  high-pass on the detector only, OFF or 40–200 Hz, so the sub does not pump the mix) and MIX (parallel
  compression). The tab shows the gain reduction live.
- **EQ:** EQ on / off, PROFILE and ten faders at 31, 62, 125, 250, 500 Hz, 1, 2, 4, 8 and 16 kHz, ±12 dB each;
  31 Hz and 16 kHz are shelves, the rest bells that narrow as they are pushed further.
- **Profiles** are starting points; changing any value afterwards shows CUSTOM.

| COMP profile | For |
| --- | --- |
| GLUE | Bus glue: techno, dark synthwave |
| PUNCH | Industrial techno: hits come through |
| PUMP | Dark synthwave, techno: the kick pumps |
| WALL | Power noise: a dense wall |
| SMASH | Rhythmic noise: parallel crush |
| DRONE | Dark ambient, drones: slow levelling |
| ACOUSMATIC | Acousmatic: keeps the dynamics |

| EQ profile | For |
| --- | --- |
| FLAT | No change |
| INDUSTRIAL | Kick weight, less mud, bite |
| POWER NOISE | Body, harsh 2–8 kHz tamed |
| RHYTHMIC | Kick and snap |
| SYNTHWAVE | Deep lows, open top |
| DARK AMBIENT | Warm and dark |
| ACOUSMATIC | No rumble, a little air |
| TEXTURE | Detail in the mids and highs |

**Angiogenesis:** nodes drift; one mutation at a time a vessel is cut or sprouts, a node buds or is absorbed, or a
node redraws its parameters. Vessels fade in and out over 120 ms; a new network crossfades from the old over half
a second, letting its tails ring. Networks are always feed-forward (no feedback loops) and stay within the
Brick's CPU budget.

With a multitrack firmware, each FM-1 track is its own IN, numbered down the left edge; only tracks heard in the
last 30 seconds are routed, and about a third pass straight to OUT. Each track sits where the FM-1 pans it,
through the network or straight to OUT: the FM-1 sends each track's pan as CC 10 on MIDI channels 1–6 (BIGORNA
from build 121, in USB TRACKS mode). A track whose pan has not arrived is centred. With BIGORNA from build 122,
LIFEBLOOD also runs the FM-1's own CHORUS, DELAY, REVERB, master compressor and ceiling after the network, from the
state BIGORNA sends (the FM-1's USB tracks are taken before its sends), and the header shows `+ FX`. Bypassed,
LIFEBLOOD is then the FM-1's own mix. Every insert, and the whole network, is
loudness-matched to its input: engaging it changes the sound, not the level.

## RECORDER

Records the other appliances and external USB audio devices, then measures, masters, remixes and exports the
takes. Takes are always recorded raw, as 32-bit float WAV at 44.1 kHz on the SD card, so nothing clips before
mastering; mastering works afterwards, on the file, and never changes the take. Design and measurements:
[app/docs/STUDIO.md](app/docs/STUDIO.md) (the appliance was first called STUDIO).

### Recording (Shift + A)

Recording happens where the music is: **Shift + A** in TRACKER, FX RACK, LIFEBLOOD, GRANOLA or DRUMATIC arms the recorder without
leaving the appliance.

- A red frame surrounds the screen (dim while armed, solid while a take runs), with a pill at the bottom: ARMED,
  REC and the take's time, or TAIL. A `!` after the time marks a dropout.
- **Play** starts a take on the first sample of the transport start; arming while the transport runs starts it at
  once.
- After **Stop** the take runs on until the output stays below −90 dBFS for 1 s, so reverb and delay tails are kept,
  up to the TAIL LIMIT. Play during the tail ends that take and starts the next. The recorder stays armed between
  takes.
- **Shift + A** again disarms it; a take in progress ends at once and is kept. Leaving the appliance disarms it.
- FX RACK records by its own transport, or by the FM-1's MIDI transport while it sends clock. LIFEBLOOD (where Play
  is the bypass) follows the FM-1's transport while it sends clock; without clock, arming starts the take at once
  and Shift + A ends it. GRANOLA and DRUMATIC start a take when a track or row starts playing, and keep the tail
  after the last one stops.
- Takes go into the loaded RECORDER session or, with none loaded, into **RECORDINGS**.

| Source | Mix | Stems (with + STEMS) |
| --- | --- | --- |
| TRACKER | The output, as heard | Each track holding notes, after its own effects and before the master effects |
| FX RACK | The rack output | Each channel, after its inserts |
| LIFEBLOOD | The network output | IN (dry) and OUT, each stereo |
| GRANOLA | The output, as heard | Each track with a sound, before LIFEBLOOD and the master effects |
| DRUMATIC | The output, as heard | Each of the eight rows |
| USB DIRECT | The device's channels summed | Each channel the device advertises |

**USB DIRECT.** In RECORDER, **Shift + A** records an external USB audio device as it is, with no appliance in
front of it. The bottom port becomes a USB host, as for FX RACK: the header says UNPLUG THE COMPUTER, THEN CONNECT
THE DEVICE, then names the device and its channels. The take follows the device's MIDI transport while it sends
clock; otherwise it starts on arming and Shift + A ends it. USB DIRECT is refused while USB DRIVE is on.

### Takes and the take's workspace

The header shows the session (RECORDINGS or SESSION N) and the card. TAKES lists the session's takes: number,
source, length and `+N` stems; an orange mark is a dropout, DAMAGED a take that did not finish.

| To | Do this |
| --- | --- |
| Select a take | Up / down (left / right jump 8) |
| Listen / stop | Play |
| Open the take's workspace | Enter |
| PROFILE, MASTER, MIX, EXPORT | F1 / F2 |
| Back to TAKES | A, or Home |
| Sessions (64) | Bank |
| General settings | Shift + Bank |
| USB DIRECT | Shift + A |

**PROFILE.** The first time, the take is measured in the background (about 14 s per 5 minutes) and the result kept
beside it in `profile.txt`. The screen shows the integrated loudness in LUFS against its target, the closest
family (NEUTRAL when none wins), the 31-band spectrum against the target curve (orange over, blue under) and up to
four one-word chips for what to fix (MUDDY, HARSH, DULL, BASS WIDE ...) or CLEAN. Enter measures again; Play
listens.

**MASTER.** The plan comes from the profile: every move rests on a measurement. Up / down move between the rows:

| Row | Does |
| --- | --- |
| TARGET | AUTO (from the evidence), STREAM (−14 LUFS) or LOUD (−10 LUFS), left / right; each tile shows the loudness it actually reaches |
| WARM – BRIGHT | The character, left / right |
| Stages | SUB, MONO, EQ, MUD, DE-ESS, AIR, WIDTH, GLUE, CLIP, LIMIT: left / right choose, Enter switches one (LIMIT stays on) |
| MIX / REMIX | The source; shown only when a remix exists |
| MASTER | Enter renders `master-N.wav` (24-bit, TPDF dither) and `master-N.txt`; older masters are kept |

The large number at the top is the loudness the settings on screen reach: dim until they are rendered, gold once
they are. Rendering shows a large percentage (5 minutes take about 46 s). **Play** plays the master at its own
level, rendering the settings first if needed. **Y** switches A/B with the raw take at the same point, brought to
the master's loudness (at most +12 dB); the RAW / MASTER tiles show which is playing. The loudness search keeps a
floor on the peak-to-loudness ratio, so a dense take comes out quieter rather than crushed.

**MIX** (takes with stems). One strip per stem, Tracker stems in their track's colour, each with a fader (−48 to
+12 dB) and a pan bar; a dim knob means as recorded. Left / right choose a strip, up / down the fader or the pan;
Enter edits (up / down, Shift for larger steps) and Enter again ends; Y returns it to as recorded.
**Shift + Enter** renders `remix-N.wav`; Play listens to the latest remix. The raw `mix.wav` never changes. Tracker
stems are taken before the master effects, so a remix of them has no sends or master effects.

**EXPORT.** Up / down choose a row, left / right a tile: what (MASTER, MIX, REMIX, STEMS: the latest master or
remix) and format (24-BIT with TPDF dither, 16-BIT with TPDF dither and noise shaping); Enter on EXPORT writes the
files into the take's `EXPORT/` folder as `TAKE-NNN-<what>-<bits>.wav`. Existing files are never overwritten.

### Sessions and settings

**Bank** opens the 8 × 8 bank of 64 RECORDER sessions: tap Bank loads the selected slot, hold Bank 0.8 s saves into
it, Enter opens its settings: MIX ONLY / + STEMS (what the next takes record), LOAD and SAVE. A session holds its
settings; its takes stay on the card. Saving RECORDINGS into an empty slot moves its takes into that session; a
slot holding another session is refused, so nothing is overwritten. The session in use stays loaded while you
switch appliances, so they record into it; a restart begins with RECORDINGS.

**Shift + Bank** opens the general settings (up / down choose a row):

- **USB DRIVE** (Enter): the SD card appears on a connected computer as an ordinary USB drive, no driver needed
  (about 30 MB/s). Eject it on the computer, or pull the cable, and the card comes back to the Brick by itself
  (CARD BACK ON THE BRICK); switching it off on the Brick works once the computer has let go of it. While the card
  is on the computer, recording, FX RACK and LIFEBLOOD wait. USB DRIVE is refused while the recorder is armed.
- **TAIL**: the TAIL LIMIT, 10, 30, 60 or 120 s (30 s at start).
- **CARD**: the card's state; Enter checks it again.

The card (FAT32 or exFAT) is mounted the first time RECORDER opens or the recorder is armed. Every take is
flushed when it ends, and its WAV sizes are rewritten every 5 s, so a power loss keeps everything up to that
point. On the card:

```
AMALTHEA/RECORDER/<RECORDINGS | SESSION-NN>/TAKE-NNN/
  mix.wav, stem-NN-<name>.wav       the raw take
  profile.txt                       the measurements
  master-N.wav, master-N.txt        masters, with the settings they were made with
  remix-N.wav, remix-N.txt          remixes
  EXPORT/                           exported files
```

A card from an earlier build keeps its takes: `AMALTHEA/STUDIO/` becomes `AMALTHEA/RECORDER/` and `INBOX` becomes
`RECORDINGS` the first time the card is read.

## HARVESTER

HARVESTER finds sound on the open internet, cuts out the part worth having, and keeps what you choose in the
card's sample archive, the store GRANOLA's picker reads. It needs Wi-Fi and the SD card.

- **MUSIC** draws from YouTube (with yt-dlp on the card), the Internet Archive and Wikimedia Commons. Its
  TYPE is **PASSAGES** (stretches of recordings, gated against pulse, silence and speech) or **ONE-SHOTS**
  (single sounds, an attack and its decay) of a KIND: ANY, PERCUSSIVE, METAL, GLASS, WOOD, MACHINES, FOUND,
  ELECTRONIC, NOISE. MIN and MAX set the length in seconds.
- PASSAGES have a **CHARACTER**, and it is a test the sound must pass, not just a search word: ANY, DRONE (a held
  note), TEXTURE (a busy surface, found or composed: rain, fire, acousmatic and granular pieces), NOISE (steady and
  unpitched), SPARSE (events with lulls between) or PITCHED (clear notes). DRONE, TEXTURE, NOISE and SPARSE mostly
  search recordings of the world (field recordings, hours-long uploads cut from inside); a recording whose
  stretches fail the test is passed over for the next one.
- **VOICES** draws spoken word on a TOPIC from YouTube, the Internet Archive, podcasts and live talk radio, cut
  at pauses so no word is ever split: WORDS, SENTENCE, PASSAGE or MIXED.

| Page | Keys |
| --- | --- |
| HARVEST | The cross chooses a sample. Enter keeps it (again: gives it back), or harvests when there is nothing yet. Play auditions. X replaces the chosen sample; hold X for a whole new harvest. Y opens SETTINGS. Bank opens the LIBRARY. |
| SETTINGS (Y) | Up / down for a row, left / right for its value. Enter on COUNT harvests. |
| SOURCES (Shift + Bank) | Enter switches YOUTUBE, ARCHIVE, COMMONS, PODCASTS and RADIO on or off. |
| LIBRARY (Bank) | F1 / F2 switch between the MUSIC and VOICES shelves. Play auditions. X deletes (YES / NO). |

Kept samples live in `AMALTHEA/SAMPLES/MUSIC` and `AMALTHEA/SAMPLES/VOICES` on the card, in a folder named for
the character (MUSIC) or topic (VOICES) they were harvested through, for example `MUSIC/DRONE/M0012 DRONE.wav`.
Each has a `.txt` beside it saying where it came from. Samples kept by builds before 113 are moved into their
folders the first time HARVESTER gets ready; WAVs you put on the card yourself stay where they are. For YouTube, put yt-dlp's standalone `yt-dlp_linux_aarch64` at
`AMALTHEA/HARVESTER/yt-dlp` on the card; without it HARVESTER uses the other sources.

## GRANOLA

Six granular tracks, each a cloud of grains drawn from a sample on the card, with a BODY of strings tuned to the
session's key. The waveform is the picture: its playhead, the grains as they start, and the lit stretch where
they may start.

A track's SOURCE can also be a synthesizer: **SYNTH** (a melody played through one of six engines, then
granulated, played by bouncing balls in BALLSY, or by up to four playheads in FUGITIVE), **LILLIPUT** (a no-input mixer),
**WEASEL** (a West Coast voice) or **HOLOS** (a whole synthesizer drawn anew as a rack of modules). Each has its
section below.

### The track page

UP / DOWN choose one of ten cells, LEFT / RIGHT change it (Shift: ten times further). Three cells hold a second
parameter under Shift: hold Shift on SPRAY and it becomes WIDTH (how far the grains spread across the stereo
image); hold Shift on BODY and it becomes TONE, on LEFT / RIGHT and in its name; hold Shift on LEVEL
and it becomes PAN. F1 / F2 change track. Play starts and stops the track you are on (its tab shows a triangle while it
plays); Shift + Play starts every track, or stops them all if any is playing. Each change shows its value and its
bar; SHAPE's also draws the grain's envelope as it morphs.

| Parameter | What it does |
| --- | --- |
| POSITION | The playhead, anywhere in the sample |
| SCAN | How the playhead travels while playing: backwards x2, still, forwards x2 |
| SIZE | Grain length, 5 ms to 1 s |
| DENSITY | 1 to 120 grains a second |
| SPRAY | How far from the playhead grains may start, up to 2 s |
| SHAPE | The grain's envelope, morphing from SMOOTH through FLAT to STRUCK |
| HARMONY | The share of grains moved to an octave or a fifth |
| BODY | How much of the sound the strings take |
| TONE (Shift on BODY) | Below the centre a resonant low-pass closes, above it a high-pass opens |
| PITCH | Transposes the grains a semitone a click (Shift: an octave), -24 to +24 |
| LEVEL | The track's level |
| PAN (Shift on LEVEL) | The track's place left to right |

- **Hold X:** a new cloud for the track (LEVEL, TUNE and FINE are kept); on a MANGLER track, a new mangle; on a
  BALLSY track, a new box; on a FUGITIVE track, a new fugue; on a LILLIPUT track, the selected channel; on a WEASEL
  or HOLOS track, the chosen module.
- **Shift + hold X:** a whole new patch from any recipe: on a SYNTH track a new sound and a new line (the cloud
  kept); on LILLIPUT and WEASEL a new patch; on HOLOS a new synthesizer.
- **FUNC + hold X:** a variation inside the recipe, on any track (see [Variations](#variations-func--hold-x)).
- **A:** the LFO page; A again returns. **Hold A:** the track's LFOs off; hold A again and they come back exactly
  as they were, routes and all. While off, the LFO page shows OFF and draws them still; only the die replaces them.
  Two tabs, F1 / F2 between them:
  - **LFOS:** four LFOs, each with its picture, SHAPE (OFF, SINE, TRIANGLE, RAMP UP, RAMP DOWN, SQUARE, STEPS,
    DRIFT), RATE (0.03 to 4.5 Hz) and PHASE. Up / Down through the rows, Left / Right change them.
  - **MATRIX:** destinations down, the four LFOs across. Move to a cell, Enter, then Left / Right set how far that
    LFO moves that destination (-100 to +100; Shift: by 25); Enter again stops. The destinations are the cloud's
    parameters, PAN, WIDTH, CUTOFF, RESONANCE and the DELAY and REVERB sends (never LEVEL or PITCH).
  - **Hold X** draws only the tab shown: new LFOs on LFOS, a new MATRIX on MATRIX.
  - **The die** (top right, Up from the first row, then Enter) rolls both tabs at once.
  A bar an LFO moves has a bright marker riding on it.
- **B:** TRACK SETTINGS, in four tabs. **Shift + F1 / F2** move between them; F1 / F2 alone still choose the track.
  - **SOURCE:** SOURCE (SAMPLE, SYNTH, LILLIPUT, WEASEL or HOLOS, below), ENGINE (SYNTH tracks), SAMPLE (or SYNTH, or RECIPE), TAPE (WEASEL), MODE (GRAINS or MANGLER on a SAMPLE track, GRAINS, BALLSY or FUGITIVE on a SYNTH track, below), MIN LOOP (MANGLER).
  - **TONE:** TUNE (semitones), FINE (cents), RING (the strings' decay), FILTER (OFF, LOW PASS, HIGH PASS, BAND PASS, NOTCH) with its CUTOFF and RESONANCE.
  - **MIX:** PAN, WIDTH, and the DELAY and REVERB sends.
  - **FADE:** FADE IN and FADE OUT (below).

  Enter on SAMPLE opens the picker, in two levels. First the folders: the top folders under `AMALTHEA/SAMPLES`
  (MUSIC, VOICES, any of your own) are tabs, left / right, and under each its folders (the HARVESTER's characters
  and topics) with how many samples each holds; Enter opens one. Then its samples: up / down move through them,
  each heard as soon as the cursor rests on it; left / right go to the next folder; Enter keeps the sample, Back
  returns to the folders. A track with a sample opens the picker on it. A sample keeps its first 40 s.
- **Y:** LIFEBLOOD over the six tracks, as a plug-in (below).
- **Hold B:** PERFORMANCE (below).
- **Shift + A:** the STUDIO recorder (below).

### SYNTH

Set a track's SOURCE to SYNTH and it plays a melody through a hybrid synthesizer instead of a sample. The melody
is never heard straight: it is recorded into the track and the grains play it, like any sample. Where the
waveform was, the track page shows the melody as a step sequence (each note a block at its pitch), with the
playhead and the grains over it.

The synthesizer joins two of Amalthea's engines, 4-OP's operators and HIVE's swarm, through one shared filter,
envelope and drive. The melodies come from VASCULAR. Everything about the sound and the melody is drawn at random
in the background; the track shows only the usual grain controls, as in sample mode.

A SYNTH track has an **ENGINE** row after SOURCE: HYBRID (the 4-OP + HIVE synthesizer), **RINGS**, FIBER, ANIMA,
RUSSOLO or OBRADOR. RINGS is Amalthea's
Mutable Instruments Rings resonator, as in the Tracker. With RINGS, the recipes are its 26 families (glass bowls,
bells and gongs, bowed metal and strings, sympathetic drones, harps and plucks, FM tines and chimes, quantized chords,
cathedral strings and the six Disastrous Peace string machines). Each note strums it and the bowed families are
bowed for as long as the note lasts. Its sympathetic strings are tuned to the session's root, and it plays in stereo.

Four more of the Tracker's engines follow, their families the recipes, each playing the melody as a Tracker track
does:

- **FIBER:** its 87 tonal families (basses, pads, strings, keys, organs, leads, plucks, bells, drones, textures,
  metal hits). Its drum kit is left out: a melody of kicks and hats makes no sense here.
- **ANIMA:** 28 families: hazes, choirs, bowls, bells, swarms, drifts, embers and the rest.
- **RUSSOLO:** 43 families of glitch, noise, bits and logic-gate tones.
- **OBRADOR:** the Oberheim-style poly's 20 families: strings, brass, PWM pads, basses, sync leads, keys, drones,
  swells, metal.

The SYNTH row in TRACK SETTINGS shows the recipe (33 for the HYBRID: keys, plucks, winds, voices, pads, drones, bass,
leads, metals and noise; 26 for RINGS, 87 for FIBER, 28 for ANIMA, 43 for RUSSOLO, 20 for OBRADOR). Left / Right choose another; Enter draws the same recipe again with a new melody. Hold
Shift + X on a SYNTH track for a new sound from any recipe of its engine and a new melody; X alone still draws a new cloud.

Sound and melody go together: each recipe plays its own kind of melody at its own tempo, in the session's key.
Drones hold a note or so a bar at 40–66 BPM, pads breathe a few long notes, textures wander irregularly, keys play
phrases, plucks run, bells ring out spaced strikes, basses riff, leads sing, metals clatter at up to 170 BPM. There
is no tempo to set. Every change is heard a moment later. Switch the SOURCE back to SAMPLE and the track plays its
sample again; the synth is kept for later.

### MANGLER

Set a SAMPLE track's MODE to MANGLER and the sample is no longer granulated but played: a stretch of it loops, cut
into pieces and spliced back in another order, then broken as each piece comes round. The first time you switch a
track to MANGLER it draws a mangle at random. The track page lights the loop on the waveform, cut where its pieces
are, with a playhead for each voice and a mark wherever a glitch broke a piece. Its ten cells:

| Parameter | What it does |
| --- | --- |
| POSITION | Where the loop starts. Moving it starts the loop there at once. |
| TRAVEL | After each pass the loop jumps on, backwards or forwards, by a share of its length; STILL at the centre |
| LENGTH | The loop, from 5 ms (a micro loop, a buzz) to 20 s, in steps |
| SPLICE | WHOLE, or 2 to 16 pieces spliced back in another order |
| GLITCH | The chance a piece breaks: a stutter, turned round, stuck like a scratched disc, an octave or a fifth away, a drop-out, or a skip to another piece |
| DIRECTION | FORWARD, REVERSE, PING-PONG or SCATTER (pieces at random, either way), drawn as arrows |
| CRUSH | Fewer bits and a lower rate, together |
| ECHO | The track's own echo, Destroy FX TRANSVERB: two heads at their own pitches (octaves, fifths, a plain echo) feeding back into themselves, so the echoes climb or fall in steps. It rings on after Stop. |
| ECHO TIME (Shift on ECHO) | The echo's buffer, 20 ms to 2 s |
| PITCH | Semitones, -24 to +24 |
| VOICES (Shift on PITCH) | 1, 2 or 3 voices in the loop at once, each elsewhere in it and at an interval of the key, spread by WIDTH |
| LEVEL (PAN with Shift) | As for the cloud |

A MANGLER track's TRACK SETTINGS has **MIN LOOP** after MODE (in place of RING), 5 ms to 500 ms, 50 ms unless set:
nothing the track plays is shorter. A GLITCH stutter repeats fewer times, a stick holds longer, the loop never
shrinks below it whatever LENGTH says, and SPLICE cuts fewer pieces rather than shorter ones; the LENGTH and SPLICE
cells show what plays. Each track has its own.

There is no tape in it: every change of pitch is sudden, never a slide. BODY, TONE and RING belong to the cloud and
do nothing here; the filter, the sends, TUNE and FINE apply. On the LFO page, the first nine destinations become
MANGLER's (POSITION to ECHO TIME). Snapshots and sessions keep the mangle.

### BALLSY

Set a SYNTH track's MODE to BALLSY and the melody is no longer drawn and granulated: balls fly in a box whose walls
are the session's key, and every hit plays the track's synth live, with its engine and recipe. The box is a
triangle to an octagon, or a circle, and can turn. The balls fall, bounce, knock into each other and wander; a hit
is as loud as it was hard. The track page draws the turning box, each wall lit as its note sounds, the balls with
their trails, and the notes flowing out to the right.

| Parameter | What it does |
| --- | --- |
| BALLS (WALLS with Shift) | 1 to 8 balls; the box's shape |
| SPEED | How fast the balls fly |
| GRAVITY (BOUNCE with Shift) | A pull down that bends their paths; how much speed a bounce keeps |
| SPIN | The box turning, either way |
| CHAOS | Each ball's pace and heading wander; at 0 the box plays loops |
| LENGTH | Each note's length, 40 ms to 4 s |
| ECHO (ECHO TIME with Shift) | Repeats, each softer and a step further along the key |
| HARMONY | The chance a hit is a strummed chord of the key |
| SCATTER (RANGE with Shift) | The chance a note is thrown a step or an octave off its wall; how many octaves the walls span |
| LEVEL (PAN with Shift) | As for the cloud |

<img src="assets/screens/granola-ballsy.png" width="1024" height="768" alt="BALLSY: balls in a turning box whose walls are lit by note" loading="lazy">

Hold X for a new box and throw the balls again. Every note stays in the key. On the LFO page the first nine
destinations become BALLSY's. Stop lets the notes ring out and fade.

### FUGITIVE

Set a SYNTH track's MODE to FUGITIVE and it becomes a fugue machine: up to four playheads, the heads, walk the
same subject and play the track's synth live, with its engine and recipe. The subject is an arpeggio of a chord
of the key on one of its degrees, spread over one to three octaves and broken in a pattern. Each head walks it its
own way, at its own pace, and answers it in the key. Every eight bars the heads meet at the top and play the same
eight bars again. Every note stays in the session's key.

The track page draws the subject as a row of notes, high notes high, each lit in the colour of the head playing
it; the heads slide over it as they walk. The cells are the chosen head's (HEAD picks it); Shift reaches the
subject's own settings.

| Parameter | What it does |
| --- | --- |
| HEAD (HEADS with Shift) | Which head the cells show; how many heads play, 1 to 4 |
| DIRECTION (CHORD with Shift) | The head's way through the subject: FORWARD, REVERSE, PENDULUM, RANDOM; the subject's chord (TRIAD, SEVENTH, NINTH, SIXTH, SUS 2, SUS 4, QUARTAL, POWER) |
| SPEED (BROKEN with Shift) | The head's pace, x1/4 to x4; the subject's pattern (UP, DOWN, UP-DOWN, DOWN-UP, CONVERGE, DIVERGE, PEDAL, LEAP) |
| TRANSPOSE (RATE with Shift) | The head's answer in the key; the subject's step, 1/4 to 1/16 T |
| OCTAVE (ROOT with Shift) | The head's octave; the degree the chord is built on |
| RATCHET (SPAN with Shift) | The chance a step is struck two to four times; the subject's span, 1 to 3 octaves |
| LOOP (REGISTER with Shift) | The chance the last two or three notes play again; LOW, MIDDLE, HIGH or TOP |
| ORNAMENT (GATE with Shift) | The chance of a grace note; how long each note sounds, 10 to 100 % of a step |
| ECHO | The chance of one or two dotted repeats, softer each time |
| LEVEL (PAN with Shift) | As for the cloud |

Hold X for a new fugue: a subject, then two to four heads, the first leading the subject, the others answering it
at the fifth or the fourth, reversed, slower or faster. Switching a track to FUGITIVE the first time draws one.
BODY, TONE and RING belong to the cloud and do nothing here. On the LFO page the first nine destinations move every
head at once. Play starts the heads at the top of the subject; Stop lets the notes go and ring out. Snapshots and
sessions keep the fugue.

### LILLIPUT

Set a track's SOURCE to LILLIPUT and it becomes a no-input mixer with eight channels: Lilliput, the FM-1 firmware
after Igor Vasiliev's NoInputMixer. Nothing goes in. Each channel's output is wired back into an input (its own,
another channel's, or a bus), and the loops sing, scream, beat and click through tubes, op-amps, filters and
brickwall limiters, with an effect rack of 23 effects.

The track page is the mixer: channels 1 to 4 on the left, 5 to 8 on the right, each a module with its number,
meter and input. Between the racks is a patch bay of the buses (MIX L, MIX R, SEND 1, SEND 2, RTN 1, RTN 2), and each
channel's input is a lead: into a jack, looped back into itself, or to another channel. Leads glow as their
channel sounds.

<img src="assets/screens/granola-lilliput.png" width="1024" height="768" alt="LILLIPUT: two racks of channel modules with a patch bay of the buses between them" loading="lazy">

**Shift + the cross** chooses a channel (up / down within its rack, left / right the other rack). Up / down choose
one of its ten cells, left / right change it:

| Parameter | What it does |
| --- | --- |
| INPUT | What the channel hears: PRE or POST (itself), MIX L, MIX R, SEND 1, SEND 2, RET 1, RET 2, NONE, or another channel |
| GAIN | The preamp, 0 to +48 dB: how hard the loop is driven |
| LIMIT | The limiter's look-ahead: the loop's delay, and so its pitch |
| FREQ | The middle filter's frequency |
| MID | The middle filter's boost or cut, or its width |
| PROTECT | The overload protection: low, it trips and cuts the loop into bursts |
| SEND 1, SEND 2 | Into the send buses and the effects |
| LEVEL | The fader; past where its loop starts to sing, it changes the whole web |
| PAN | Where it sits in the mix, and so what the MIX-fed channels hear |

**Hold X** draws the selected channel anew; **Shift + hold X** draws a whole patch from any of 25 recipes (DRONE,
WHISTLE, SIREN, GEIGER, SWARM, BEATING, CHOIR, ENGINE, INSECTS, SONAR and more). TRACK SETTINGS' RECIPE row steps
through them: left / right the next or previous recipe, Enter another of the same. A new patch is played into for
its first seconds, so silent loops wake and every patch comes out about as loud. On the LFO page the first nine
destinations move every channel at once. Snapshots and sessions keep the patch.

### WEASEL

Set a track's SOURCE to WEASEL and it becomes a modular voice in the spirit of a Buchla Music Easel, bent towards
acousmatic work: tape, splices, chance and space rather than keyboard notes. Eight modules are always connected,
and a pin matrix says what moves what:

| Module | What it is |
| --- | --- |
| PRINCIPAL | A complex oscillator, with FM and ring modulation from the MODULATOR and a wavefolder |
| MODULATOR | A second oscillator: an LFO, locked to a ratio of the PRINCIPAL, or free; with noise |
| GATES | Two low-pass gates, each a vactrol model: quick to open, slow to close |
| REELS | Tape: up to four heads read splices at any speed, either way, from the track's sample or the voice's own 8-second tape, recorded as it plays |
| ENVELOPES | Two function generators, fired by the pulse, every second or fourth pulse, or by chance |
| RANDOM | A source of uncertainty, stepped and smooth, with a memory it sometimes repeats |
| SEQUENCER | The pulse and five steps, free or in the session's key |
| SPACE | Three tuned combs, a smear and an orbit: the sound circling |

The track page is the panel: each module a tile with a live picture (the folded wave, the vactrols lighting, the
heads moving on the tape, the envelopes, the random memory, the steps, the orbit). Jacks light where a module is
patched, and the chosen module's leads are drawn between them.

| To | Do this |
| --- | --- |
| Choose a module | Shift + the cross (up / down the other row of tiles) |
| Choose one of its cells | Up / down |
| Change it | Left / right |
| Open the PATCH | Enter (Enter or Back closes it) |
| Draw the chosen module anew (in the PATCH: the pins) | Hold X |
| A whole new patch, from any of 37 recipes | Shift + hold X |

The **PATCH** shows one source at a time, its twelve destinations as large tiles with their amounts: Shift + left /
right the previous or next source, up / down a destination, left / right its amount (-100 to +100). TAPE in TRACK
SETTINGS opens the picker for the sample the REELS read; RECIPE steps through the recipes (Enter: another of the
same). A recipe draws from archetypes and patching gestures, so no two patches are alike, and every draw is
checked so that it plays. A new patch speaks at once and finds its level as it starts. On the LFO page the first
nine destinations are its macros. Stop lets the voice go and its space rings out. Snapshots and sessions keep the
patch.

### HOLOS

Set a track's SOURCE to HOLOS and every draw puts together a whole synthesizer from the pieces of Amalthea's other
engines, drawn as a two-row Eurorack-style rack:

- **SEQ:** what plays it: DRONE, LINE (a melody, as the SYNTH's), TURING, EUCLID or CHANCE, all in the session's key.
- **VOICE:** what sounds: WEASEL's complex oscillator, a 4-OP pair, HIVE's swarm, a string, a struck modal body,
  RUSSOLO's noise, LILLIPUT's no-input loop, or one of the SYNTH's six engines played live.
- An optional **PARTNER** crossing the voice, a **VCA**, up to three processors (filters, gates, folders, combs,
  tape, diffusion and the native effects) and **OUT**.
- Up to four **modulators** patched to any knob, nine **MACRO** faders and a **SCOPE**.
- Four layouts: CHAIN, CROSSED, FEEDBACK (a loop through two stages) and SPLIT.

The track page shows one row of the rack at a time: panels of their own widths and colours, knobs that turn as they
are modulated, and leads showing the wiring and each modulator's target. The chosen module's knobs are the cells
below it.

| To | Do this |
| --- | --- |
| Move along the rack | Shift + left / right |
| The other row | Shift + up / down |
| Choose a knob | Up / down |
| Turn it | Left / right (Shift: five times as far) |
| Another module of its kind in its place | Enter |
| The chosen module's values drawn anew | Hold X |
| A whole new synthesizer, from any of 30 recipes | Shift + hold X |

Thirty recipes (OBSIDIAN, GNASH, CATHEDRAL, RUST ... FILAMENT) weigh what is drawn and how dark or harsh it leans;
TRACK SETTINGS' RECIPE row steps through them (Enter: another of the same). Every draw is checked to be playable.
On the LFO page the first nine destinations move the MACROS, and the knobs are seen turning. Play starts the SEQ
from its start; Stop ends the notes and lets the tails ring out (a tail that never dies goes after 20 s).
Snapshots and sessions keep the rack whole.

### Variations (FUNC + hold X)

Hold FUNC and hold X for a variation: a new patch inside the track's recipe. It sits beside hold X (a module, a
channel, the cloud) and Shift + hold X (a whole new patch, from any recipe). Each variation goes a different
distance: on HOLOS always a sharp one; elsewhere mostly a nudge, sometimes a turn, now and then nearly a new draw.
The popup names the recipe and says VARIATION. It also works in TRACK SETTINGS.

- HOLOS, WEASEL and LILLIPUT vary their patch.
- A SYNTH track varies its sound and line; in BALLSY and FUGITIVE the box or the fugue stays.
- A SAMPLE track varies its cloud or, on a MANGLER track, its mangle.

A variation keeps the recipe, the track's settings, its LFOs and its matrix.

### PERFORMANCE (hold B)

Hold B on the track page, in TRACK SETTINGS or on the LFO page and PERF appears beside LB. Now change anything:
values, LFOs, hold X, MODE, the mixer, octaves, the key, the effects, LIFEBLOOD, even recall a snapshot. Hold B
again and everything returns to how it was when PERF began, while what plays keeps playing, with no jumps. A
snapshot stored during PERF keeps what you hear; a session saved during PERF saves the state before it. Leaving
GRANOLA ends PERF.

### Recording (Shift + A)

As in the Tracker: Shift + A arms the STUDIO recorder. A take starts when a track starts playing and keeps its tail
after the last one stops. Takes go into the loaded STUDIO session or RECORDINGS, as the mix you hear and, with
MIX + STEMS, a stem per track.

### Key

Every session has one ROOT and SCALE, set in SESSION SETTINGS; a blank session starts in a random one. The SYNTH tracks are quantized to it. Samples are
not analysed when they load: tune each one by ear with PITCH (and TUNE and FINE) to fit what the SYNTH tracks play. The strings and HARMONY only ever use the key's root, fifth, octaves and third, so they stay in key
whatever the sample.

### Fade in and fade out

TRACK SETTINGS' FADE tab sets how long a track takes to rise to its level when Play starts it (FADE IN) and to fall
to silence when Play stops it (FADE OUT), from OFF to a minute (left / right a step, Shift four). Both follow a
gentle curve, so material enters and leaves a performance smoothly. A fading track keeps playing until it is
silent, and Play pressed mid-fade turns it round with no jump. At OFF a track starts and stops at once, as before.
Sessions and snapshots keep both.

<img src="assets/screens/granola-settings-fade.png" width="1024" height="768" alt="TRACK SETTINGS' FADE tab: FADE IN and FADE OUT, each drawn as a ramp" loading="lazy">

### Snapshots and sessions

As in the Tracker and LIFEBLOOD:

- **Bank:** SNAPSHOTS. The cross chooses one of 32; a tap loads it, a hold stores it. A snapshot holds the whole
  machine as it was when stored: every track (its sound and level, its sample or SYNTH with its engine, recipe and
  melody, its LILLIPUT, WEASEL or HOLOS patch, MODE, MIN LOOP, octave, whether it plays, mute and solo), the key, the delay, reverb and compressor, the Outbox routing,
  whether LIFEBLOOD is on, and LIFEBLOOD's network with its settings. Recalling a snapshot starts and stops the
  tracks as they were (snapshots stored before build 131 leave play alone); loading a session starts nothing. It loads any sample that differs (the old one plays until the new one is
  in) and renders a SYNTH again when its sound, melody or key changed. Snapshots in sessions saved before build 111
  held only the sounds and still recall those alone: store them again to make them whole.
- **Shift + Bank:** SESSIONS. A tap loads, a hold saves. Enter opens the SESSION SETTINGS: KEY (ROOT,
  SCALE), DELAY (TIME, FEEDBACK, TONE, LEVEL), REVERB (DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL) and
  COMP (THRESHOLD, RATIO, ATTACK, RELEASE: the TRACKER's compressor, on the mix before the DELAY and REVERB), and
  OUTBOX while an Elektron Outbox 8 is connected (below); F1 / F2 move between them. Up from the top row reaches
  the **+**: Enter on it gives a new, blank session (see [Starting, leaving and switching off](#starting-leaving-and-switching-off)).

  The DELAY's **TONE** colours the echoes against the source. FLAT sits in the middle of its bar; to the left the
  echoes turn DARK (a low-pass, down to 200 Hz), to the right BRIGHT (a low cut, up to 3 kHz). It works inside the
  delay's loop, as on tape and analogue delays: the first echo is coloured, and each repeat a little more, so dark
  echoes keep darkening as they fade.

A session keeps the samples, every track (with its mute and solo), the snapshots, the effects and LIFEBLOOD. Leaving GRANOLA offers to
save it; coming back starts blank.

**Stopping** a track ends its notes and lets every tail ring out: a HOLOS rack's release, echoes and rooms, a
WEASEL's space, LILLIPUT's send effects, and the master DELAY and REVERB.

### Octave (Shift + up / down)

On the track page, **Shift + up / down** moves the track an octave up or down, three at most either way, as in the
Tracker. It works whatever the track plays (a sample, MANGLER, or SYNTH, where the whole melody moves) and is heard
at once; not on a LILLIPUT, WEASEL or HOLOS track. A large overlay shows the arrow and the octave for a moment; the track's tab keeps a small +1 or −2 while
it is moved. Sessions and snapshots keep it.

### Mixer (FUNC + Bank)

As in the Tracker: six channels, one per track, each with its level fader, a meter, mute and solo. Left / right
choose the track, up / down the row; Enter begins and ends an edit: level uses up / down (Shift: ten times
further), mute and solo any direction. Cancel ends the edit, then leaves; FUNC + Bank again returns to the track.
The fader is the track page's LEVEL (so snapshots keep it), with a mark at 75 %, the track's own level. Several
solos may be on; mute wins. A muted track is silent everywhere: its DELAY and REVERB sends, its LIFEBLOOD lane
and its Outbox 8 output.

### LIFEBLOOD inside GRANOLA

Y opens LIFEBLOOD with the six tracks as its inputs. Its controls are LIFEBLOOD's own; Bank opens its snapshots
and Shift + Bank its settings. It has no USB input and no sessions of its own: it is saved with the GRANOLA
session. Back returns to the field and then to the track; on the field, F1 (lit amber there, F2 a dim white)
returns to the track too. The network keeps playing until you leave GRANOLA. The DELAY and REVERB follow the network.

### Elektron Outbox 8

GRANOLA can play through an Elektron Outbox 8, putting its tracks on eight separate outputs.

1. Power the Outbox from its USB POWER port (a charger or a computer).
2. Open GRANOLA with nothing plugged into the Brick's USB-C port. After three seconds the port turns host.
3. Connect the Outbox's USB DATA port to the Brick. Its light turns blue and OUTBOX 8 CONNECTED appears.

If the Outbox was plugged in first, unplug it and plug it in again. A computer plugged in while GRANOLA hosts
the port gets it back after a few seconds. Leaving GRANOLA returns the port to the computer too.

**SESSION SETTINGS > OUTBOX** (shown only while the Outbox is connected) is a grid: a row for each of the six
tracks and the MIX, and a column for each output, lit where the row goes and showing its level. Left / Right step
a row through OFF, one output (1 to 8) or a pair (1-2, 3-4, 5-6, 7-8). By default the tracks go to 1 to 6, leaving
7-8 free. The routing is saved with the session.

- A track is taken after its whole chain (grains, BODY, filter, LEVEL and PAN).
- Every output carries the master effects (build 112). Each track gets the compressor as the mix has it, and its
  share of the one DELAY and REVERB, set by its own sends: a track with its sends at 0 comes out dry, and a track's
  tail stays on its output after it stops. Nothing is run twice, so the Brick's load barely changes. The effects
  no longer have outputs of their own.
- The MIX is the finished mix, with the effects, compressed and limited.
- The Brick's own headphone jack keeps playing the whole mix.
- The Outbox's setup is read, never changed: the bottom line shows its OS, or a warning (for example
  OUT 7-8 ARE CV) to fix in Elektron's own setup page.

<img src="assets/screens/granola-settings-outbox.png" width="1024" height="768" alt="The OUTBOX tab: a row for each track and the mix, a column for each output" loading="lazy">

With LIFEBLOOD playing (not bypassed), its OUT becomes six lanes, one for each track's destination, and its
field draws them as six ports on the right. A track passing straight through keeps its own lane; every other
vessel into OUT is given a lane at random, drawn again whenever the network grows (X) or rewires (A). So the
network's effects wander across the Outbox's outputs, never into a track whose row is set to OFF: set a row to
OFF to keep LIFEBLOOD away from it. Bypassed, each track plays its own output again.

<img src="assets/screens/granola-lifeblood-lanes.png" width="1024" height="768" alt="LIFEBLOOD inside GRANOLA with OUT split into six lanes" loading="lazy">

Standalone LIFEBLOOD and FX RACK don't offer the Outbox: they use the USB-C port for the FM-1.

## DRUMATIC

An industrial drum machine of up to eight rows, shown left to right along the top line. Each row is a whole drum
voice with its own sequencer, and the rows can follow and modulate each other. DRUMATIC is the first icon on the
second home page: press down from the bottom row of the first page.

A blank session shows one row. The **+** at the far end of the top line adds the next row of the kit (F2 past the
last row reaches it; Enter adds the row and selects it), up to eight, after which the + is gone. A row on its own
plays a pattern of its own rather than following a row that isn't there. Sessions saved before build 139 show all
eight rows.

<img src="assets/screens/drumatic-rows-one.png" width="1024" height="768" alt="A blank DRUMATIC session: one row and the + to add the next" loading="lazy">

Each row plays its own drum machine, its **ENGINE** (ROW SETTINGS, SOUND, first row; left / right change it):
HOLOS, BDSM, GLEETCH, NEURAL or BYTEME. Any mix is allowed, four NEURAL rows beside two HOLOS and two GLEETCH rows
for instance. Each row keeps a patch of each engine, so switching back and forth loses nothing; switching to an
engine the row never played draws it a patch. Sessions saved before build 137, when one ENGINE served the whole
session, keep that engine on every row. The rows, their mix, the LFOs, the transport, snapshots, sessions and
LIFEBLOOD work the same way in all five. The recipes cover eight roles: KICK, SNARE, HATS, METAL, NOISE, PERC,
TEXTURE and PULSE; the first kit draws one row of each role, in that order.

<img src="assets/screens/drumatic-row-engine.png" width="1024" height="768" alt="ROW SETTINGS, SOUND: ENGINE set to BYTEME, then RECIPE, TUNE, FILTER, CUTOFF and RESONANCE" loading="lazy">

### HOLOS

The default. Every row is a whole HOLOS rack, as on a GRANOLA HOLOS track: a SEQ that plays the rhythm (a PATTERN,
or FOLLOW, which answers another row's hits), a drum VOICE (KICK, SNARE, HATS, CLAP, or a HOLOS voice played as a
drum), processors and modulators. A LINK modulator reads another row's signal; the row plates show a cable between
rows that listen to each other. 29 recipes (PISTON, GABBER, FORGE, SWARF, ANVIL, WHITEOUT, TURBINE, ACID BATH ...).

On the ROW page, Shift + the cross chooses a module of the rack, up / down a knob, left / right turn it, and
Enter swaps the module for another of its kind.

### BDSM

Every row is a percussion synthesizer after the Body Synths Metal Fetishist: a saw or square oscillator with a
pitch envelope, a noise crossfade, a driven LP / HP filter that can sing on its own, RUST / CORROSION distortion,
and an asymmetric-clipping VOLUME. Every envelope is decay-only. A menu effect (2ND OSC, PHASER, FLANGER, CHORUS)
and MOD ASSIGN complete the voice.

There are no steps to write: rhythms are found. TEMPO divides the session's clock (/8 to X8; at X8 a long DECAY
drones), RANDOM SKIPS skips steps, RANDOM STEP MOD sends a random value each step to PITCH, NOISE or CUTOFF, and
STEPS locks them into a loop of 2 to 32 steps or lets them run free. Two patch cables per row take the instrument's
self-patches (CLOCK > TRIG, CLOCK > INPUT, a dead cable and more). 51 recipes (IRON LUNG, RUSTED HEART, WALL OF
HISS, ACID BILE ...), many after the pages of its Preset Book.

The ROW page shows the row's panel in six sections: OSCILLATOR, FILTER, VOLUME and EFFECT above, SEQUENCER and
PATCH below. Shift + left / right choose a section, Shift + up / down the other row of sections, up / down a
control, left / right turn it. **Enter** is the TRIGGER button: it strikes the row, playing or not.

### GLEETCH

Every row is one part of Inear Display's Ephemere, an FM percussion synthesizer: two sines in FM with feedback, a
resonant LP / HP / BP / NOTCH filter, an amp envelope and a pitch envelope (with LOOP), DRIVE and LEVEL. Sixteen
knobs have a RANDOM range under them, moving the knob anew on every hit. TRIG (the share of hits that play), RAND
(random velocity), VELO (velocity tracking) and MONO / POLY come along.

Its sequencer is Euclidean: STEPS, PULSES, ROTATE, ACCENTS and CLOCK, with a GLITCH layer (ratchet ROLLS at a RATE,
GHOST notes, pitch JUMPs, MUTATE). Every draw belongs to its place in the loop, so the loop repeats as it is unless
MUTATE lets it change. 48 recipes, six per role, including Bref's kick.

The ROW page shows the row's panel in seven sections: OSC, FILTER, AMP ENV and PITCH ENV above, OUT, RHYTHM and
GLITCH below. The cross works as in BDSM; **FUNC + left / right** sets the knob's RANDOM range; **Enter** strikes
the row.

### NEURAL

Every row is a whole network after Audio Damage's Axon 3: seven neurons, each with a voice of its own, so one row
plays a whole pattern.

- **The network.** Neuron 1 hears the clock, one pulse per step of the row's CLOCK. Each neuron counts the pulses it
  hears; when the count goes past its THRESHOLD (0 to 16) it fires: it strikes its voice, sends a pulse to every
  neuron listening to it, and starts counting again. OFFSET is where the count starts after a reset. The network
  has no loops: a connection that would make one is refused (NO LOOPS).
- **Per neuron:** LIKELIHOOD (whether its voice sounds; the pulse goes on regardless), VELOCITY and VEL RAND, and a
  RATCHET with its own chance, SIZE and REPEATS. Every chance belongs to its place in the bar, so a pattern repeats
  until the network or a threshold changes.
- **Per voice:** a sine or rounded triangle carrier with FM under its own envelope, a BEND envelope on the pitch,
  TIMBRE (fold and crush), a KLIK, a metallic 606 / 808-style noise mixed with white noise, and an LP / BP / HP
  filter. Voices can modulate each other through their FM and AM inputs and outputs. Each has LEVEL, PAN, a DELAY
  send, MUTE and SOLO.

14 recipes, each a kit of seven voices on a network of its own style (BASIC NET, HOUSE SYNAPSE, POLYRHYTHM MILL,
CASCADE ... ACID NEURON).

The ROW page draws the network on the left (neuron 1 in the middle, 2 to 7 round it, the connections, each
neuron's count against its threshold, a flash as it fires) and the selected neuron's sections on the right: NET,
TRIG, OSC, ENV, KLIK, VCF and MIX. The row plate shows the network firing in miniature.

| To | Do this |
| --- | --- |
| Choose a section | Shift + left / right |
| Choose a neuron (and its voice) | Shift + up / down |
| On NET: choose the target neuron | Up / down |
| On NET: the target listens to the selected neuron, or stops | Right / left, or Enter |
| Elsewhere: choose a control, turn it | Up / down, left / right |
| Elsewhere: strike the neuron's voice | Enter |

Hold X draws a new network and thresholds, the voices kept; neuron 1 always takes another rate, so the whole
network counts afresh. FUNC + hold X moves the voices and keeps the network. Shift + hold B draws the section shown
for the selected neuron (on NET, a new network).

<img src="assets/screens/drumatic-neural.png" width="1024" height="768" alt="A NEURAL row: seven neurons and their connections on the left, the NET section on the right" loading="lazy">

### BYTEME

Every row is NightRadio's Relic Waves, rebuilt from the app itself. It is pure synthesis, no samples: a **CODE**
(eight hex digits) makes twelve sounds, one on each pad, by FRACTAL, SPECTRUM or FM synthesis (the ALGORITHM; RANDOM
picks for each pad), through Relic's own stages. The pads play as Relic's sampler plays them, into a RELIC FX bus
(Relic's reverb and echo) that every BYTEME row shares. A new code's sounds are made in the background: the row
keeps playing its last sounds until they are ready, then fades into them.

**BITSTREAM**, BYTEME's sequencer, chops breaks:

- **The break.** A GROOVE gives the kicks and snares (BREAK, JUNGLE, 2-STEP, HALFTIME, FOOTWORK, DEMBOW, BROKEN,
  DRILL, ELECTRO, SKIP, LIMP, SEVENS, CLAVE, SHUFFLE, STOMP, SCATTER), with hats, ghost notes and pickups. DENSITY
  sets how much of it plays; even at 100 % the gaps between hits vary.
- **The edits.** The loop is cut into slices. CUT moves them and plays some backwards; SPLIT replays them at ×2,
  ×1.5, ×3 or ×½, for 32nds and triplet feels.
- **The phrase.** Each pass re-edits some slices (EVOLVE), the phrase ends in a fill, and LOOP (1 to 32 passes)
  starts it over. Rolls come only with RATCHETS on.
- **STATES.** Each hit recalls one of eight STATES of the sound: PAD, PITCH, LEVEL, ENVELOPE, GATE, PAN, REVERB and
  ECHO. The SOURCE says which: ROLE (the default: kicks take the low STATES, snares the middle, hats the high),
  STEPS, BITS, CHAIN or GRAY. WANDER moves the STATE now and then; a step can LOCK its own STATE, and with GLIDE it
  glides into it instead of snapping.

The ROW page has five sections: **CODE** (the code and the twelve pads as waveforms, each lit as it plays), **SOUND**
(ALGORITHM, VOLUME, TRANSPOSE, STEREO), **BITS** (GENERATOR, GROOVE, SPLIT, CUT, EVOLVE, LOOP), **STATES** (the eight
as coloured glyphs) and **STEPS** (SOURCE, WANDER, and the loop as the pass plays it, each step in the colour of its
STATE). Shift + left / right choose a section, Shift + up / down the pad, up / down a control, left / right turn
it. On CODE, right is Relic's NEXT and left goes back through the codes played; a LOCKed pad keeps the sound it has
when the code changes. **Enter** strikes the selected pad.

16 recipes, two per role (BIT KICK, FM THUMP, FRACTAL SNAP ... CHAIN BASS). Hold X draws a new rhythm, the sounds
and STATES kept; FUNC + hold X moves the STATES and the sound and keeps the rhythm; Shift + hold B draws the section
shown (on CODE, a new code).

<img src="assets/screens/drumatic-byteme.png" width="1024" height="768" alt="A BYTEME row: the CODE with twelve pads as waveforms, SOUND, BITS, STATES and STEPS" loading="lazy">

### Controls

| To | Do this |
| --- | --- |
| Previous / next row | F1 / F2 |
| One row more (up to eight) | F2 past the last row, to the **+**, then Enter |
| Start / stop this row | Play |
| Start / stop all rows | Shift + Play |
| A new rhythm for the row (at least half its hits move) | Hold X |
| A new patch: a whole row from any recipe of the engine | Shift + hold X |
| A variation in the row's tone, the rhythm kept (the popup says VARIATION) | FUNC + hold X |
| The selected module or section drawn anew, the rest of the row kept (the popup says RANDOM) | Shift + hold B (ROW page) |
| ROW SETTINGS | B |
| The LFO page | A |
| LIFEBLOOD over the rows | Y |
| PERFORMANCE on / off | FUNC + B |
| Arm / disarm the recorder | Shift + A |
| Snapshots / sessions / mixer | Bank / Shift + Bank / FUNC + Bank |

Shift + hold B keeps what makes the module itself: a HOLOS module keeps its kind (a SEQ its tempo, a LINK the row it
listens to); a BDSM, GLEETCH, NEURAL or BYTEME section draws within ranges that always sound, and a rhythm section
always gives another rhythm.

### Row settings (B)

Three tabs; Shift + F1 / F2 move between them, F1 / F2 alone still choose the row. Up / down choose a row of the
tab, left / right change it.

- **SOUND:** ENGINE, RECIPE (Enter draws the same recipe again), TUNE, FILTER, CUTOFF, RESONANCE.
- **RHYTHM:** the Tracker's timing. CLOCK (1/8 to 4X of the session tempo), DIRECTION (the Tracker's 19 walks;
  FORWARD to begin with), LENGTH (3 to 32 steps), SHIFT (rotates the pattern) and SWING (SESSION, or the row's
  own). LENGTH and SHIFT apply to a PATTERN; a FOLLOW row shows FOLLOWS and the row it answers. In BDSM, CLOCK,
  LENGTH and SHIFT become TEMPO, STEPS and SKIPS; in GLEETCH and BYTEME, LENGTH and SHIFT become STEPS and ROTATE.
  A NEURAL row has CLOCK, RESET (NEVER, or every 1, 2, 4 or 8 bars), THRESHOLDS (every threshold but neuron 1's
  one up or one down: sparser or denser), SHIFT (the pattern moved along) and SWING. Then the FEEL, below.
- **MIX:** LEVEL, PAN, WIDTH, and the DELAY and REVERB sends. Each row's REVERB send starts at 0; a new draw keeps
  what you set.

**The FEEL.** The RHYTHM tab ends with three rows, in every engine. Every new rhythm (hold X, a new row, a
variation, Shift + hold B on a rhythm section) is drawn within them, and changing them moves the rhythm playing.

- **DENSITY:** the share of the steps that play, 30 % to begin with (5 of 16). In BDSM it sets the SKIPS, in
  GLEETCH the PULSES, in NEURAL the thresholds and likelihoods.
- **COMPLEXITY** (20 % to begin with): how often a bar plays up: it stops and starts again, skips ahead, loops its
  last steps, rushes or drags, drops a step, or the fourth bar gets a fill. At 0 % the rhythm plays strictly; more
  COMPLEXITY never makes it much busier.
- **RATCHETS:** OFF to begin with. Enter switches them on, and left / right set their share. OFF means no hit ever
  repeats, fills included, whatever the engine's own knobs say. BDSM gains repeats of its own when they are on.

Sessions saved before build 140 keep playing as they did.

<img src="assets/screens/drumatic-feel.png" width="1024" height="768" alt="ROW SETTINGS, RHYTHM: CLOCK, DIRECTION, LENGTH, SHIFT, SWING, then DENSITY, COMPLEXITY and RATCHETS" loading="lazy">

### Session settings

Enter in the session bank (Shift + Bank) opens them on TEMPO; F1 / F2 move between the tabs:

- **TEMPO:** TEMPO (10–300 BPM), SWING, ROOT and SCALE. A blank session draws its tempo anywhere in that range, and
  a random ROOT and SCALE.
- **DELAY**, **REVERB** and **COMP**, as in GRANOLA.

### Keeping time

All the rows run on one clock. Lengths and the row CLOCK make polymeters and polyrhythms, but nothing runs free:
the sequencers step on the transport, the row LFOs and the racks' modulators cycle on divisions of the tempo,
locked to the bar, and a row started late is in step with the others. A drawn pattern's length meets the bar (8,
16, 32 and the like; 3, 6, 12 or 24 on a triplet division); one draw in eight is any length.

Hold X never repeats a rhythm: in every engine at least half of the row's hits move each time (the row is drawn
again until they do). Every draw places steps of its own and now and then takes a style from outside the recipe; a
loop that hits nearly every step can become much sparser.

### Stopping

Play (or Shift + Play) stops the sequencer, never the sound: the voice's release and every tail ring out (the
rack's echoes, springs and rooms, and the master DELAY and REVERB). A row falls quiet once silent; a tail that
never dies is let go after 20 s.

### The LFO page (A)

As in GRANOLA: each row has its own four LFOs and its own matrix, on two tabs (F1 / F2). An LFO's RATE is a
division of the tempo, from 4 BARS to 1/16, with dotted and triplet values. **Hold X** draws only the tab shown
(new LFOs, or a new MATRIX); **the die** draws both. In the matrix, the first nine destinations are the engine's macros.

### PERFORMANCE (FUNC + B)

FUNC + B turns PERFORMANCE on and off; a PERF badge top right lights a disc for each button held. While it is on,
X, A, Y and B are played: each acts while held and stops the moment it is let go. Nothing they do is kept, and
leaving DRUMATIC ends PERFORMANCE. All four can be held together or in turn; each press draws anew. Shift + A still
arms the recorder.

| Hold | Does |
| --- | --- |
| X: SHUFFLE | The rows trade their steps in pieces of half a beat, a beat or half a bar: each row plays another row's steps on its own sound (a kick keeps the bar's first piece). Now and then a piece breaks (STUTTER, REPEAT, HALF or DOUBLE time) or a row twists (a jump in pitch, a filter, a throw into the DELAY or REVERB, an accent, a gap at the end of the bar). |
| A: WOBBLE | Three to eight rows take one to three LFOs of their own on tempo divisions (pan, width, cutoff, resonance, pitch, level, the sends, the engine's macros), fading in, and out when A is let go. |
| Y: GATE | The rows playing are muted and opened in rhythm, in slices of a step, half a beat or a beat, shared by every row and never across a beat. In every slice at least one row plays and one is muted; the kick plays the bar's first slice. What already rings rings on through a mute. The gating repeats every bar. |
| B: FREEZE | The last beat, half beat or step is caught and played over and over, in time, in place of the rows. The sequencers run on underneath, so letting go lands back on the beat. |

The row plates show what is happening: the number of the row whose steps a row plays, a hazard frame for a twist,
a wave for a wobble, slats across a shut row, ice round the plates during a freeze. The foot names what is held.

### Snapshots and sessions

- **Bank:** SNAPSHOTS, 32. A tap recalls, a hold stores. A snapshot holds the whole machine: every row (its ENGINE,
  its patches of all five engines, its loop, its LFOs and matrix) with whether it plays, its mute and solo, the rows
  shown, the clock, the key, the effects, and LIFEBLOOD's network and whether it is bypassed. What a HOLOS rack's
  SEQ has made up while playing is given back on recall. Recalling one starts and stops the rows as they were; rows
  still playing keep their place on the clock.
- **Shift + Bank:** SESSIONS, 64. A tap loads, a hold saves; Enter opens the session settings. Loading a session
  never starts or stops a row. The **+** above the slots (up from the top row), then Enter, gives a new, blank
  session.
- **FUNC + Bank:** the mixer: LEVEL, MUTE and SOLO for each row.

Leaving DRUMATIC offers to save the session; coming back starts blank.

### Recording (Shift + A)

As in GRANOLA: Shift + A arms the recorder, a take starts when a row starts playing and keeps its tail after the
last one stops. With + STEMS each row gets its own stem.

### LIFEBLOOD inside DRUMATIC

Y opens LIFEBLOOD with the rows as its inputs, as in GRANOLA. Its controls are LIFEBLOOD's own; Bank opens its
snapshots and Shift + Bank its settings. It is saved with the DRUMATIC session. Back returns to the field and then
to the rows, and the network keeps playing until you leave DRUMATIC.

## ARSONIST

A generative band of eight members playing metal, industrial, krautrock, post-metal and post-punk. Each member is a
track with an instrument (an ENGINE): guitars and bass played on a six-string neck through pedals, an amp and a
cabinet; a sampled drum kit; an FM drum machine; an orchestra; synthesizers. A STYLE steers everything that is
drawn: the band, its sounds, the tuning, the riffs, the drums and the song. ARSONIST is on the second home page,
beside DRUMATIC.

The guitars, bass, sampled drums and orchestra play from sample packs that you put on the card yourself: **the
release does not include them** (see [The sample packs](#the-sample-packs)). Without them those members are silent;
the synthesizers and the FM drum machine still play.

A session starts blank: one INTRO in a random style, its band and a random key. Leaving ARSONIST and coming back,
or restarting, gives a new blank session.

<img src="assets/screens/arsonist-band.png" width="1024" height="768" alt="ARSONIST's BAND page: the style GREY, the tempo, the song strip, and eight member plates" loading="lazy">

### The band

Eight members, each a track. Each style draws its own band from its own lineups: an industrial band is two
mechanical rhythm guitars, bass, the drum kit and/or the FM drum machine and one or two VAP synths; a krautrock band
has an organ and VAP arpeggios. Members a band doesn't need are **OFF** (a dimmed plate). Any engine can still be
put on any track:

| ENGINE | What it is |
| --- | --- |
| RHYTHM | A rhythm guitar, one or two guitarists (left and right) |
| LEAD | A lead guitar |
| BASS | A bass guitar |
| DRUMS | A sampled kit (CROCELL, NAKED or MULDJORD), each hit with its close and room mics, never the same hit twice in a row |
| OBRADOR, HIVE | Amalthea's synthesizers, with pads, drones, stabs and textures |
| ORCHESTRA | Choir, strings, tremolo strings, organ and brass |
| VAP | The Tracker's virtual-analog voice: acid, Reese and other basses, arpeggios, leads, pads, and industrial noises (STATIC, CLANK, ZAP, BABBLE) |
| FM DRUMS | The Tracker's FM drum machine, one voice per sound, with patterns of its own |
| OFF | No member |

The guitars and bass are played on a six-string neck in the session's TUNING: palm mutes, tremolo picking, strums,
bends, slides and vibrato. Each guitar, bass and synth plays through its own board of six pedals (boosts,
distortions, fuzzes, chorus, flanger and more); guitars and bass then through an amp and a cabinet. All of it is on
screen and can be drawn anew.

Each member is levelled automatically to its place in the band, so a new rig never upsets the balance; LEVEL then
moves it from there. After STOP nothing hums on: the synthesizers fade out within three seconds, while guitars,
drums and the DELAY and REVERB keep their natural tails.

### Pages

| Page | Open it with | What it shows |
| --- | --- | --- |
| BAND | Home, Back, or Y from TRACK | The style, the tempo, the play state, the song strip (the part playing lit), and eight plates: each member's engine, the part it plays now, a level meter |
| TRACK | Y, or Enter on the BAND | The chosen member up close: the fretboard lit where the strings ring, or the kit, or the synth's panel; its board of pedals, amp and cabinet; the knobs of the unit chosen |
| TRACK SETTINGS | B | The member's settings, in two tabs (below) |
| LFOS | A on the TRACK page | The member's four LFOs and their MOD MATRIX (below) |
| SONG | A | The song, part by part (AUTOMATIC mode; in MANUAL mode A opens the ARRANGER, below) |
| SNAPSHOTS | Bank | Twelve snapshots |
| SESSIONS | Shift + Bank | 64 sessions; Enter opens the SESSION SETTINGS |
| MIXER | FUNC + Bank | LEVEL, MUTE and SOLO per member |

On the BAND page the cross (or F1 / F2) chooses a member. F1 / F2 choose the member on the TRACK, TRACK SETTINGS and
MIXER pages too. A part in a metre other than 4/4 shows it in the BAND header and on the SONG.

### Controls

| To | Do this |
| --- | --- |
| Start / stop: on the SONG page the song from the part chosen; anywhere else the part chosen on the SONG, looping | Play |
| A new part for the member, in the part's type, always clearly different | Hold X |
| A new sound for the member: its rig, kit or synth patch | Shift + hold X |
| A variation of the member's part: the riff stays recognisable | FUNC + hold X |
| A new part of any kind for the member, in the part playing; the others untouched | Shift + hold B (BAND) |
| The member out of the part playing, or back in (its plate shows WAITING) | Shift + Enter (BAND) |
| Arm / disarm the STUDIO recorder | Shift + A |
| The member's part as the next or previous type it can play, drawn anew, whatever the song's part is (drums: the next feel) | Shift + up / down (TRACK) |
| The member's part as any type it can play | Shift + hold A (TRACK) |

The X gestures work on the BAND, TRACK and TRACK SETTINGS pages. **Shift + hold B** on the BAND lets the drums draw
any feel at its own pace: a blast at twice the part's tempo over a slow intro, for instance. The part's name shows
it (BLAST 2X) and the popup the drums' BPM; FUNC + hold X variations keep that feel and pace.

**Stop** cuts nothing: guitars and bass ring and die away like strings let go, the orchestra lets go, the synths
release and fade, the drums ring. The same when a snapshot's part leaves a member out or a member is taken out.

**The song plays only on the SONG page.** Every other page loops one part: the one chosen on the SONG (or the one a
snapshot brought back). Leave the SONG page while it plays and the part chosen there loops from the next bar.

### TRACK (Y)

| To | Do this |
| --- | --- |
| Choose a unit (a pedal, the amp, the cabinet, the kit, the synth's VOICE) | Shift + left / right |
| Choose a knob | Up / down |
| Turn it | Left / right (Shift: further) |
| A pedal on or off | Enter |
| The unit drawn anew, its kind and its knobs | Shift + hold B |

<img src="assets/screens/arsonist-track-rhythm.png" width="1024" height="768" alt="A rhythm guitar's TRACK page: the fretboard, a flanger pedal, the amp and the cabinet, and the pedal's knobs" loading="lazy">

<img src="assets/screens/arsonist-track-drums.png" width="1024" height="768" alt="The DRUMS member's TRACK page: the kit, with MULDJORD chosen" loading="lazy">

### TRACK SETTINGS (B)

Two tabs, as in GRANOLA: **PLAY** (ENGINE, PLAY MODE, CLOCK, TIGHT, DYNAMICS, PALM MUTE, DOUBLED) and **MIX** (LEVEL,
PAN, WIDTH, DELAY SEND, REVERB SEND). Shift + F1 / F2 change the tab. Up / down choose a row within it, left / right
change it (Shift: further). Rows a member's engine has no use for are not shown.

- **ENGINE:** any of the engines above, or OFF. A new engine draws its sound and its parts in every part of the song.
- **PLAY MODE** (OBRADOR and HIVE): LINEAR, or **GRANULAR**, below.
- **CLOCK:** the member's part at /4, /3, /2, 2/3, x1, 3/2, x2, x3 or x4 of the part's tempo. At /2 the member's part
  spans two passes of the riff, at x2 it plays twice in one. It starts again with each new part of the song. Fills
  and crashes follow only drums at x1. Snapshots keep it.
- **TIGHT:** the player, from loose to machine-tight. **DYNAMICS:** how much the strength of the playing moves.
- **PALM MUTE** (guitars and bass): how far palm mutes damp the strings.
- **DOUBLED** (guitars): ONE GUITAR, or TWO GUITARS, left and right.
- **LEVEL**, **PAN**, **WIDTH**.
- **DELAY SEND** and **REVERB SEND:** to the master DELAY and REVERB. A new song starts with every send at 0, so the
  effects are only what you dial in.

<img src="assets/screens/arsonist-settings-play.png" width="1024" height="768" alt="TRACK SETTINGS, PLAY tab, for a rhythm guitar: ENGINE, CLOCK, TIGHT, DYNAMICS, PALM MUTE and DOUBLED" loading="lazy">

**GRANULAR.** An OBRADOR or HIVE member can play through GRANOLA's grains: what the synth plays goes into its last
six seconds, and what you hear is a cloud of grains read from them. The TRACK page then has a GRAINS panel after the
VOICE: POSITION (how far back, NOW to 4 S AGO), SIZE, DENSITY, SPRAY, SHAPE, HARMONY, PITCH and DRY (the synth heard
as well). Shift + hold B on GRAINS draws a new cloud as the genre likes it: a frozen blizzard in black metal, a slow
fog in doom, machinery in industrial, a shimmer in krautrock. New songs use it now and then.

### LFOS (A on the TRACK page)

Each member has four LFOs and a MOD MATRIX, as in GRANOLA and DRUMATIC. Their RATE is a division of the tempo, so
they stay locked to the part. **A** on the TRACK page opens them; A again, Back or Cancel returns. **Hold A** (on the
TRACK page or here) switches the member's LFOs off and on, kept as they are.

- F1 / F2: **LFOS** (four, each a SHAPE, a RATE and a PHASE) or **MATRIX** (each destination's depth from each LFO).
- Up / down a row, left / right its value (Shift: further). On the MATRIX, left / right choose the LFO and Enter
  edits the cell.
- The die above the first row: Enter draws the LFOs and their routes anew. **Hold X** draws the tab shown anew.
- What they reach, never pitch and never level: every member's PAN and its DELAY and REVERB sends (and WIDTH where it
  does something); guitars' and bass's amp tone knobs, cabinet and pedals; OBRADOR's, HIVE's and VAP's own sound
  (filter, timbre, envelopes, drive, noise) and pedals; a GRANULAR cloud's grains. DRUMS, FM DRUMS and ORCHESTRA:
  the sends and PAN.
- A new sound starts without LFOs. The TRACK page marks a member with LFOs with a small wave top right, and each knob
  an LFO moves with a wave over its dial. Sessions and snapshots keep them.

<img src="assets/screens/arsonist-lfo.png" width="1024" height="768" alt="A member's LFOS: four LFOs with their shape, rate and phase" loading="lazy">

### SONG (A)

The song, built part by part: a part on each row. Up / down choose a part; Shift + left / right choose the column,
left / right change it.

- **#:** the part's place. Left moves it up the song, right down.
- **TYPE:** the part's feel (BLAST, HAMMER, SKANK, DOOM, MOTORIK, MATH, POLY, DRIVE ... see
  [Genres and styles](#genres-and-styles)). Changing it (or Shift + up / down anywhere on the row) draws the part
  anew in that type, at a tempo suited to it. A duplicate is named after its part: INTRO B, INTRO C ...
- **TIMES:** how often it plays, 1 to 16. Below 1 the part is removed (never the last one).
- **THEN:** how it hands over to the next part: STRAIGHT, FILL, BREAK, GUITAR ALONE or CRASH.
- **TEMPO:** the part's own tempo (FUNC: by ten).

Marks under each type show which members play in it. **Enter** on a part shows its lineup: the eight members, each
IN or OUT. The cross chooses a member, Enter puts it in or out (a member brought in with nothing to play is given a
part), Shift + left / right change its engine (the same in every part), and the X gestures act on it. B or Cancel
closes the lineup. A member keeps its instrument and sound for the whole song; a part chooses who plays.

<img src="assets/screens/arsonist-song.png" width="1024" height="768" alt="The SONG page: the top bar, the song strip, and eight parts with their type, metre, times, transition and tempo" loading="lazy">

**The top bar**, left to right: CLEAR ALL, COPY, PASTE, **-** and **+**. Up from the first part reaches the +;
left / right move along the bar, down returns to the parts. F2 also goes to the +, F1 to the -.

- **CLEAR ALL** asks CLEAR or KEEP, then leaves the song as one fresh INTRO, as in a blank session. The band, its
  sounds and the KEY are kept.
- **COPY** puts the part chosen on the clipboard as it is now (every member's part, its TIMES and THEN), then
  returns to the parts so you can choose where it goes.
- **PASTE** asks OVERWRITE or KEEP, then replaces the part chosen with the copy. It is dim until something is
  copied. The clipboard is not saved with the session.
- **-** asks DELETE or KEEP for the part chosen (never the last one).
- **+** asks NEW or DUPLICATE: a new part after the one chosen, or a copy of it that is then changed on its own.
  Its lineup opens.

| On the SONG page | Do this |
| --- | --- |
| The part chosen drawn anew in its type (a new tempo proposed) | Hold X |
| The part's members' parts drawn anew over its chords | FUNC + hold X |
| A whole new song in the style: parts, arrangement and sounds | Shift + hold X |

<img src="assets/screens/arsonist-song-lineup.png" width="1024" height="768" alt="A part's lineup over the SONG page: eight members, each IN or OUT" loading="lazy">

### Snapshots (Bank)

Thirty-two snapshots, eight to a row. A hold stores one: the part looping (the one chosen on the SONG) and the whole sound as it is:
the members, their rigs and settings, the mix, the style, the tuning and the key. A tap (or Enter) recalls it: it
plays, coming in at the next bar if something is already playing, and its part loops. Recalling a snapshot leaves
the song's arrangement as it is, so you can keep versions of a part and switch between them freely.

### AUTOMATIC and MANUAL (the ARRANGER)

SESSION SETTINGS > SONG > **MODE** chooses how the song is made. It is saved with the session.

- **AUTOMATIC:** the song is drawn and arranged part by part on the SONG page, as above.
- **MANUAL:** the song is an arrangement of snapshots. Build the band's sound and a part, store a snapshot, change
  them and store another, then arrange the snapshots on the **ARRANGER**.

In MANUAL mode, A on the BAND opens the ARRANGER; A again opens PARTS (the SONG page above: the machine's own parts,
looping like every page but the arranger); A again returns to the BAND.

On the ARRANGER each row is a snapshot, with its TIMES (1 to 16) and THEN. Its TEMPO is the snapshot's part's tempo,
shown but not changed here. Shift + left / right choose the column: # moves the row up or down the song, SNAPSHOT
steps through the snapshots stored. **Enter** loads the row's snapshot into the machine, its sound and its part, to
work on. The top bar works on rows: + adds a row after the one chosen, holding the first stored snapshot not yet in
the song; - asks, then deletes the row; COPY and PASTE copy a row (PASTE asks OVERWRITE first); CLEAR ALL asks, then
empties the song.

**Play** on the ARRANGER plays the song of snapshots from the row chosen. Each row plays its snapshot's whole
machine (the members, their rigs, the style, the tuning, the key, the DELAY and REVERB) and its own part at its own
tempo. The sound changes exactly where the row starts. The song of snapshots is saved with the session; the
snapshots themselves never carry it.

<img src="assets/screens/arsonist-arranger.png" width="1024" height="768" alt="The ARRANGER: three rows, each a snapshot with its times, transition and tempo" loading="lazy">

### Session settings

Shift + Bank, then Enter. F1 / F2 choose the tab, up / down a row, left / right change it.

- **STYLE:** GENRE, then the STYLE within it (below); the last choice of each is ANY. Changing either keeps the song
  (its parts, their order and tempi), voices the band for the new style and draws every part again in its type; the
  parts' lineups go back to the style's own.
- **KEY:** ROOT and SCALE (any of the 38). Every part is drawn in the key. Changing it moves the parts into the new
  key and keeps the riffs. **Hold X** on this tab draws a random key that suits the genre.
- **SONG:** MODE (AUTOMATIC or MANUAL, above); TUNING (E, E FLAT, D, C or B standard; the riffs stay where they sit on
  the neck, so the KEY moves with the strings); TEMPO (every part's tempo moved together); SONG END (AGAIN plays the
  song again, STOP stops at its end); MASTER (the master level).
- **DELAY** (TIME, FEEDBACK, TONE, LEVEL) and **REVERB** (DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL), as in GRANOLA,
  fed by each member's sends.
- **CREDITS:** Enter shows the samples' and the amps' credits and licences (below).

<img src="assets/screens/arsonist-session-style.png" width="1024" height="768" alt="SESSION SETTINGS, STYLE: GENRE POST-PUNK, STYLE GREY" loading="lazy">

<img src="assets/screens/arsonist-session-song.png" width="1024" height="768" alt="SESSION SETTINGS, SONG: MODE, TUNING, TEMPO, SONG END and MASTER" loading="lazy">

### Genres and styles

| GENRE | STYLES | What it plays |
| --- | --- | --- |
| BLACK METAL | HUNGER, FROST, NIGHTSIDE, ASHEN, MARCH, VOID, MIST | Tremolo-picked chords and melodies, blasts, skank beats and double bass; atmospheric and psychedelic variants |
| DOOM | FUNERAL, PYRE | Slow, crushing parts; FUNERAL holds one or two chords for bars, PYRE is psychedelic doom with organ and fuzz |
| SLUDGE | MIRE | Swung riffs, bluesy bends, fuzzed guitars and bass |
| INDUSTRIAL | FOUNDRY, PISTON, RUST | Mechanical chugs and staccato chords locked to the kick, the FM drum machine, VAP basses and noises |
| KRAUT / SPACE | MOTOR, ORBIT | Long hypnotic MOTORIK and DRIFT parts, guitar ostinatos, root bass, organ and VAP arpeggios |
| POST-METAL | TIDE, MONOLITH, PRISM, FRACTURE | Long builds from clean arpeggios to walls; odd metres (7/8, 5/4, 11/8, 13/8), polymetres and polyrhythms |
| POST-PUNK | GREY, CRYPT, STATIC, SPLINTER | Cold wave and dark wave: the bass carries the tune, thin clean chorused guitars, driving hats, floor toms or a drum machine |

The part TYPES are the feels a part is drawn in. Every type can sit in any song; the style chooses which ones a new
part draws: BLAST, HAMMER, SKANK, PUNK, DOUBLE BASS, HALF TIME, DOOM, WALTZ, GALLOP, INTRO, SLUDGE, DIRGE, SPIRAL,
MOTORIK, SWELL, STOMP, MACHINE, DRIFT, MATH, POLY, CREST, TRIBAL, BUILD, DRIVE, TOMS and COLD. MATH is always in an
odd metre; POLY cycles a riff of five, seven or nine sixteenths over 4/4, with the kick following it across the
barline.

Intros vary: the drums have twelve intro grooves (tribal toms, the ride's bell, a heartbeat, a snare march, cymbal
swells, tom rolls ...), and the guitars open with arpeggios, strums, tremolo, drones, an ostinato or a slow melody,
weighted by genre.

**ANY.** GENRE: ANY means every style of every genre; STYLE: ANY means every style of the genre. Each member is
then drawn in a style of its own (its sound, its rig and its parts; the BAND plates and the TRACK page show it), and
each part is drawn in the style of one of the members. The KEY holds them together. Shift + hold X on a member
gives it a new style.

### Recording (Shift + A)

As in GRANOLA: Shift + A arms the STUDIO recorder. With + STEMS each of the eight members gets its own stem.

### The sample packs

The guitars, the bass, the three drum kits and the orchestra play from nine sample packs, `.arsn` files, about
1.9 GB together: `guitar`, `bass`, `crocell`, `naked`, `muldjord`, `choir`, `strings`, `brass` and `organ`. They
live on the SD card, in `AMALTHEA/ARSONIST/`.

**The installer puts them there.** Tick ARSONIST on the [install page](https://nzimas.github.io/amalthea/install.html),
download *ARSONIST's sounds* (one 1.9 GB file) and drop it on the page with the build. The packs are checked on the
card before they replace anything, and later updates keep them, so you only need the file once. A card is needed
in the Brick.

To build them yourself instead, [app/tools/arsonist/make_pack.py](app/tools/arsonist/make_pack.py) makes them from
the freely licensed libraries below, downloaded and unpacked into one folder (it needs Python with numpy, and
ffmpeg); copy the result to `AMALTHEA/ARSONIST/` with a card reader or the RECORDER's USB DRIVE:

```
make_pack.py <libraries folder> <output folder> [pack ...]
```

| Pack | Library | Licence |
| --- | --- | --- |
| crocell | DrumGizmo CrocellKit | CC-BY 4.0 |
| naked | Wilkinson Audio Naked Drums | CC-BY 4.0 |
| muldjord | DrumGizmo MuldjordKit 3 | CC-BY 4.0 |
| guitar | FreePats FSBS Electric Guitar Direct | CC0 |
| bass | Karoryfer Black And Blue Basses | CC0 |
| strings, brass, organ | VSCO 2 Community Edition | CC0 |
| choir | MuseScore General | MIT |

The sources and their licences are listed in [ARSONIST.md](app/docs/ARSONIST.md#sources-that-may-ship-licences-checked-on-the-source-pages).
Without the packs, the BAND page names what is missing (NO SAMPLES) and the guitars, bass, sampled drums and
orchestra are silent; VAP, OBRADOR, HIVE and FM DRUMS still play. A missing kit falls back to one that is there.

### Credits and licences

The CREDITS page (SESSION SETTINGS > CREDITS, Enter) carries the attributions:

- CrocellKit: Crocell, JBOsound, Lars Muldjord, CC-BY 4.0.
- MuldjordKit 3: Lars Muldjord, CC-BY 4.0.
- Drum samples provided by DrumGizmo.org (the kits mixed to close and room and trimmed).
- Naked Drums by Wilkinson Audio, CC-BY 4.0.
- Guitar: FreePats FSBS Direct, CC0.
- Bass: Karoryfer Black And Blue, CC0.
- Strings, brass, organ: VSCO 2 CE, CC0.
- Choir: MuseScore General, MIT.
- Amps and pedals: Guitarix, GPL.

<img src="assets/screens/arsonist-credits.png" width="1024" height="768" alt="ARSONIST's CREDITS page" loading="lazy">

## PARLIAMENT

The appliances together. PARLIAMENT has eight **seats**: each holds one track of the TRACKER, DRUMATIC, GRANOLA or
ARSONIST, worked with that appliance's own pages and gestures. PARLIAMENT owns what is around them: the tempo, the
key, the master effects, LIFEBLOOD, the snapshots and the sessions. It is on the home screen's second page, after
ARSONIST. Like every appliance it starts blank: eight empty seats.

<img src="assets/screens/parliament-chamber.png" width="1024" height="768" alt="PARLIAMENT's chamber: the tempo, the key and the beat above eight seats, five of them taken" loading="lazy">

### The chamber

Eight seats in two rows of four; the cross or F1 / F2 chooses one. A seat shows its appliance's mark and colour, its
sound's name and kind, a play lamp and a level meter. The tempo, the key and four beat lamps are at the top.

| To | Do this |
| --- | --- |
| Take an empty seat: choose the appliance (left / right), and a new track is drawn in it | Enter on an empty seat |
| Open the seat's track in its own appliance | Enter on a seat |
| The seat's settings page in its appliance | B |
| The seat's track drawn anew | Hold X |
| A new sequence, the sound kept | Shift + hold A |
| A new sound, the sequence kept | Shift + hold X |
| Empty the seat (asks KEEP / EMPTY) | Shift + Enter |
| Start or stop the seat chosen | Play |
| Start every seat, or stop them all | Shift + Play |
| Arm / disarm the recorder: PARLIAMENT's mix and a stem per seat | Shift + A |

The appliance cards show how many of each one's tracks are seated, out of how many it has (TRACKER 12, DRUMATIC 8,
GRANOLA 6, ARSONIST 8).

<img src="assets/screens/parliament-choose.png" width="1024" height="768" alt="Choosing the appliance for a seat: TRACKER, DRUMATIC, GRANOLA and ARSONIST cards" loading="lazy">

What a new seat gets:

- **TRACKER:** a track with a new instrument and new notes.
- **DRUMATIC:** a random drum machine (HOLOS, BDSM, GLEETCH, NEURAL or BYTEME) and a whole row from its recipes.
- **GRANOLA:** a source that needs no sample (SYNTH, LILLIPUT, WEASEL or HOLOS) and a whole patch. SOURCE can still
  be set to SAMPLE on the track's settings.
- **ARSONIST:** a member with a random instrument, its sound and a part, in any genre and style. A drummer (DRUMS, FM
  DRUMS) has GENRE, STYLE and PART at the start of its KIT panel: change one and its pattern is drawn anew in it.

### Each seat plays alone

- Play starts or stops one seat. The first seat started starts the clock; every appliance runs from it.
- A seat started while others play **waits for the next bar** (its lamp blinks gold with the beat), then plays from
  its first step, in time with the others.
- A seat stopped lets its notes ring.
- An ARSONIST seat loops one part. Its song belongs to ARSONIST's own sessions.

### A seat open

The seat's appliance draws its own pages, showing the seat's track alone. Everything works as in that appliance,
except:

- **F1 / F2** (on the seat's main or settings page) move to the previous or next seat taken; **Back** or **Home**
  returns to the chamber.
- **Play** is the seat's.
- **Y**, **Bank**, **Shift + Bank** and **FUNC + Bank** are PARLIAMENT's: LIFEBLOOD, SNAPSHOTS, SESSIONS and MIXER.
- GRANOLA's PERF and DRUMATIC's PERFORMANCE are off: LIFEBLOOD performs.
- On an ARSONIST member's TRACK page, A opens its LFOS.

<img src="assets/screens/parliament-seat-1.png" width="1024" height="768" alt="A seat open: a DRUMATIC NEURAL row" loading="lazy">

### One tempo, one key, one master

PARLIAMENT's TEMPO (40 to 290), ROOT and SCALE are written into every appliance seated: a new key moves the
TRACKER's notes, renders GRANOLA's SYNTH lines again, and moves DRUMATIC and ARSONIST with it. The master DELAY,
REVERB and COMPRESSOR are PARLIAMENT's, fed by every seat's sends, and the mix ends in a limiter.

### Pages

- **Y: LIFEBLOOD** over the eight seats, each an input. Back, Home or F1 on the field returns. **Play is BYPASS**
  there, as in every LIFEBLOOD.
- **FUNC + Bank: MIXER.** A fader per seat in its appliance's colour. Left / right (or F1 / F2) choose the seat, up /
  down move its fader at once (Shift: 10% steps). A seat's level moves its sends with it.
- **Bank: SNAPSHOTS** (32). Hold stores, tap recalls. A snapshot is the whole machine: the seats and which of them
  play, the tempo, the key, the master, LIFEBLOOD, and each appliance's own sound and patterns. Tapped while seats
  play, it waits for the next bar (its tile blinks) and comes in on the bar line: the seats it starts join there,
  the seats it stops play to the bar line and ring.
- **Shift + Bank: SESSIONS** (64). Tap loads, hold saves; the + above the slots gives a blank session. Enter opens
  SESSION SETTINGS: TEMPO (TEMPO, ROOT, SCALE), DELAY, REVERB and COMP, F1 / F2 changing the tab.

<img src="assets/screens/parliament-snapshots.png" width="1024" height="768" alt="PARLIAMENT's 32 SNAPSHOTS, three stored" loading="lazy">

<img src="assets/screens/parliament-mixer.png" width="1024" height="768" alt="PARLIAMENT's MIXER: a fader per seat" loading="lazy">

A session holds every appliance's own session in its folder, `parliament-session-slots/slot-NN/`. The installer asks
whether to install PARLIAMENT, like every appliance.

## Bluetooth MIDI

The Brick does MIDI over Bluetooth LE (BLE-MIDI) both ways, and in both roles at once: a phone, tablet or computer
can connect to it, and it can connect to BLE-MIDI controllers.

Open it from the home screen (a short press of **Bank**, then BLUETOOTH) or from the Tracker: **Dashboard
(Shift + Back) > DEVICE > BLUETOOTH**. The page has four switches (Enter
flips one; Left is OFF, Right is ON) and, below them, the devices:

| Switch | What it does |
| --- | --- |
| BLUETOOTH | The radio. Off by default; the setting is kept across restarts. |
| CLOCK OUT | While the Tracker plays: MIDI clock (24 a beat), Start and Stop. Not sent while the Tracker follows a clock. |
| NOTES OUT | Each track's notes on its own MIDI channel (track 1 on channel 1 .. track 12 on channel 12), with note offs at the end of each gate. |
| FOLLOW CLOCK | An incoming clock sets the tempo (the header shows it as `EXT`; the session keeps its own tempo), and Start, Continue and Stop drive the transport. |

- **Connecting to the Brick.** It advertises as **AMALTHEA**. On a Mac: Audio MIDI Setup > MIDI Studio >
  Bluetooth (the Bluetooth icon), then Connect. On iOS: the Bluetooth MIDI page of your app. Once linked it is
  listed on the page as LINKED, with its name; Enter on it disconnects it. The Brick keeps the same address, so a
  host sees one Brick across restarts.
- **Connecting to a controller.** With the page open, the Brick searches; BLE-MIDI devices it finds are listed.
  Enter connects (a yellow square while linking, green and LINKED once connected). The Brick remembers that
  controller and reconnects to it whenever it is switched on nearby. Enter on a linked controller disconnects and
  forgets it.
- **Playing in.** Notes from any linked device play the selected track's instrument, with velocity; a note off
  releases it. All Notes Off and All Sound Off release every held note. Incoming notes are never sent back out.
- **Pairing.** None to do in most cases. A controller that asks for encryption pairs by itself (no code); one that
  asks for a passkey cannot be used, since the Brick has no keypad.

## Bluetooth speakers and headphones

The Brick plays its stereo output to a Bluetooth speaker or pair of headphones, or to two at once (A2DP, SBC at up
to 328 kbit/s each). Only the mix travels; nothing comes back.

- **Choosing one.** The BLUETOOTH page (above) lists the speakers and headphones it finds nearby, a cone beside the
  name, along with the MIDI devices. Put the speaker in pairing mode; Enter on it pairs, plays to it and remembers
  it. Its line then says PLAYING. Enter again lets it go and forgets it.
- **Two speakers.** Enter on a second speaker plays to it as well: both get the whole stereo output at the same
  quality as one. A third waits (TWO SPEAKERS PLAY ALREADY) until you let one go. The two can sound a few tens of
  milliseconds apart, as each speaker buffers on its own. While the BLUETOOTH page is open with one speaker playing,
  the Brick looks for others, which can break the sound up for a moment.
- **Coming back.** The remembered speakers are reconnected whenever Bluetooth is on and they can be reached.
  The Brick keeps one address, so a speaker paired once knows it again.
- **The Brick's own speaker** and the headphone jack go quiet while a Bluetooth speaker plays, as when a cable is in
  the jack, and come back when it stops.
- **Volume.** The volume keys set the Bluetooth level too. USB audio out stays at line level.
- **Why it stopped.** When a speaker refuses or cannot be reached, the reason shows at the top of the page.
- **Latency.** Bluetooth audio runs about 150 to 250 ms behind the jack, as Bluetooth audio does everywhere: fine for
  listening, not for playing in time with the jack.

<img src="assets/screens/bluetooth-speaker.png" width="1024" height="768" alt="The BLUETOOTH page: the switches, a linked MIDI controller and a speaker marked PLAYING" loading="lazy">

## Wi-Fi

DEVICE SETTINGS > WI-FI joins one wireless network (WPA / WPA2 personal, or open). Switch WI-FI on: the networks
in range are listed under it, strongest first, with their signal; secured ones carry a padlock. Enter on a
network opens a keyboard for its password (the D-pad moves, Enter types; the wide keys switch to capitals or
symbols, add a space, delete, and OK). The card at the top shows the network, its signal and the Brick's
address. The network is remembered and rejoined at every start while Wi-Fi is on; Enter on it again forgets it.
WEP and enterprise networks are not supported. Wi-Fi brings [updates](#updating-recovery-and-going-back-to-stock)
without a computer.

## Effects

The same inserts serve every instrument: Tracker FX columns, FX RACK slots and LIFEBLOOD nodes. Every parameter is
shown in its real unit.

- **Drive and destruction:** DISTORTION, SATURATION, OVERDRIVE, FUZZ, RECTIFY, DIODE, RAT DRIVE, WAVEFOLD, AMP
  SIMULATOR, BIZTORTION, FRACTURE 2, CRAZY IVAN, BITMURDERER, BITCRUSH, RATE REDUCE, LO-FI, CRUSHCLONE, CYANIDE,
  POLARIZER, ANGR, MULTIBAND DIST, DISINTEGRATE, BITGLITTER, PAFNUTY.
- **Filters and colour:** LOWPASS, HIGHPASS, MULTIMODE FILTER, FREQUALIZER, COMBULATOR, RESONATOR, REZ SYNTH.
- **Time and space:** QDELAY, CHOWMATRIX, CLOUDSEED SPACE, CLOUDS GRANULAR, RINGS, BEADS, SOFTCUT, TRANSVERB.
- **Motion:** TREMOLO, PAN, ROTOR, FLANGER, PHASER, TREMOSQUARE, GATE SHAPER, CHOPPR, RING MOD, FREQ SHIFTER,
  WARPS.
- **Cuts, repeats and glitches:** STUTTER, OOPS, BUFFER OVERRIDE, LIVECUT, SUPATRIGGA, BEAT REPEAT, TIME SHAPER,
  JUMBLR, SCRUBBY, GLITCHLETS, SKIDDER, GLITCHSHIFTER, PITCHNASTY, AMALGAM, GEOMETER, REPSYCHO.
- **Spectral and voices:** BROKENFFT, TREEMONSTER, SMR, VOCODER, MDA VOCODER, TALKBOX.
- **RANDOM**: a different effect each time it is drawn.

Rhythmic effects follow the FM-1's MIDI clock or the session tempo and realign on Start. Their sources, licences
and adaptations: [native effects](app/docs/NATIVE-EFFECTS.md), [ported inserts](app/docs/INSERT-PORTS.md),
[effects and references](app/docs/EFFECTS-AND-REFERENCES.md).

## Updating, recovery and going back to stock

- **Update over Wi-Fi:** with Wi-Fi joined, the home screen offers each new build (YES / NO). Only builds signed
  by the Amalthea release key are accepted; one that needs a new system asks for the installer.
- **Update from a computer:** the [install page](https://nzimas.github.io/amalthea/install.html) with Amalthea on
  the home screen. It copies your sessions to the computer first.
- **Choosing the appliances:** the install page asks which appliances to install; the home screen shows only those.
  Install again with other ticks to change the choice (the Brick keeps it in `appliances.amalthea`). Ticking
  ARSONIST installs its sounds on the SD card (see [The sample packs](#the-sample-packs)).
- **Sessions on the computer:** they live on the Brick in `/mnt/UDISK/tracker-linux` (`session-slots/`,
  `fx-session-slots/`, `lifeblood-session-slots/`, and `studio-session-slots/` for RECORDER). The installer
  copies all four (and the device and Bluetooth settings) on every update; you can also
  `adb pull /mnt/UDISK/tracker-linux` at any time.
- **Takes:** RECORDER's takes, masters and exports are on the SD card, under `AMALTHEA/RECORDER/`, never in the
  internal memory. Copy them with USB DRIVE (RECORDER, Shift + Bank) or by reading the card in a computer.
- **Recovery:** if an installation is interrupted, the Brick's boot manager never boots a half-written system: it
  stays in a RAM recovery shell reachable over USB (ADB). Press Install on the install page again to finish it.
- **Stock:** on the [install page](https://nzimas.github.io/amalthea/install.html), *Go back to the stock system* writes back the stock backup the installer took.
