# TRACKER

TRACKER is a twelve-track generative tracker. Each track is a pattern of up to 16 steps in six columns, and each
column has its own length, clock and direction, so columns of different lengths drift against each other. Each
track has twenty-one instrument slots, one synthesis engine each, two insert effect columns, and sends into a master
chain of effects.

Almost everything can be written by hand or drawn at random with X. Draws stay in the session's root and scale,
and every draw can be undone.

<img src="assets/screens/tracker.png" width="1024" height="768" alt="TRACKER's pattern page: six columns of sixteen rows, track number large in its colour" loading="lazy">

## Buttons

The manual names the Brick's buttons by what they do.

| Button | Name here | Use in TRACKER |
| --- | --- | --- |
| D-pad | Cross | Move cursor; change values while editing |
| Bottom-right (Start) | Enter | Begin edit; press again to commit it |
| Bottom-left (Menu) | Play | Play / stop |
| Bottom-middle (Select) | Bank | Patterns; with Shift, sessions; with FUNC, mixer |
| L1 | Shift | Hold for alternative function |
| R1 | FUNC | Hold for second alternative function |
| L2 | Back | Previous page; with Shift, dashboard |
| R2 | Home | Pattern page |
| F1 / F2 (below screen) | F1 / F2 | Previous / next track (lit dim blue) |
| X | X | Draw at random: tap for options, hold to draw |
| Y, A, B | Y, A, B | LIFEBLOOD, column settings, track settings |

"Hold" means 0.8 s. A held button acts once, and letting it go does not act again.

## Starting and leaving

TRACKER is the first appliance on the home screen. It always starts blank and stopped: no session is loaded and
nothing is saved unless you save it. A blank session has a random tempo between 10 and 300 BPM and random root
and scale, and every track starts on a drawn sound. Leaving TRACKER and opening it again also starts blank.

To leave, hold **FUNC**, then also hold **Shift** (the other order is undo). A prompt asks CANCEL / OK, then SAVE
BEFORE EXIT? NO / YES. YES saves into the session slot that is loaded (or the one selected) and returns to the home
screen; NO discards the work and returns.

## Pattern page

The page shows the current track's sixteen rows in six columns of equal width. The track's number is large, top
right, in the track's colour.

| Column | Holds |
| --- | --- |
| NOTE | Pitch in session's scale, OFF or TIE, with its length, pan, volume and sends, each with its own condition |
| INST | Instrument slot for row (`--` follows track's instrument) |
| MOD1 / MOD2 | Modifier: empty (`---`), OFFSET (`+02`), TRANSPOSE (`T+2`), RANDOM (`RND`), SHUFFLE (`SHF`), CHORD or ARP |
| FX1 / FX2 | Insert effect with its dry/wet mix, its LENGTH in steps, RANDOM, LFO and their conditions |

| To | Do this |
| --- | --- |
| Move | Cross |
| Change track | F1 / F2 (full-screen banner names track) |
| Edit cell | Enter. Left / right select field, up / down change it, Enter commits |
| Browse cell's tabs while editing | F1 / F2 (two tabs are shown at a time) |
| Transpose whole track an octave | Shift + up / down |
| Clear whole track | Shift + B |
| ERASE mode | Shift + Enter. Move anywhere and Enter clears cell; Shift + Enter again leaves |
| Select several rows | FUNC + F1 / F2 (up / down from cursor); Enter then edits them all, ERASE clears them |
| Rotate column one step | Shift + F1 / F2 (backward / forward; other columns stay) |
| Play / stop | Play |
| Track settings | B |
| Column settings | A |
| LIFEBLOOD over twelve tracks | Y |
| Master effects | Shift + Y |
| Arm / disarm recorder | Shift + A |
| Patterns / sessions / mixer | Bank / Shift + Bank / FUNC + Bank |
| Dashboard | Shift + Back |

An edit is pending until you press Enter: nothing is stored before that. Opening another page (A, B or Y, for
instance) drops the edit and leaves the cell as it was. While a value changes, its name and value are shown large
for a second.

<img src="assets/screens/note-edit.png" width="1024" height="768" alt="Editing note: value shown large, with note's tabs above" loading="lazy">

### NOTE

Up / down on the note changes its pitch in semitones. Below the lowest note come `---` (empty), OFF and TIE. While
you scroll the note itself it is auditioned at once, also when TRACKER is stopped or the track muted. LENGTH,
the other parameters and conditions change silently.

NOTE cell has nine tabs: note, LENGTH (1–64 steps), PAN, VOLUME, and sends DELAY, REVERB, ABRASION,
CORROSION and MODULATION. Each tab holds its value and then its own CONDITION. Shift moves values in larger
steps.

- PAN, VOLUME and sends are locks on the track's own values. One step below 0 a lock returns to TRACK (the
  track's value); up from TRACK starts at the track's value.
- Step volume is relative to the track fader.
- A note's PAN, VOLUME and sends hold from its start until the next note plays. Track level and pan glide over
  5 ms, so panning consecutive notes apart does not click.

### INST

INST cell holds the slot (1–21, or `--` for the track's own instrument) and, on a tab of its own, its
CONDITION. **FUNC + tap X** on INST plays the track's instrument on the scale's root in octave 4, so you can hear a
sound without writing a note.

### FX1 and FX2

Each FX column plays one insert effect at a time on the track. The cell has four tabs, each followed by a tab with
its CONDITION:

- **EFFECT / MIX:** up / down on EFFECT chooses the effect (its name appears large), DRY/WET sets the mix (0 % is
  dry, 100 % fully processed; a newly chosen effect starts at 50 %), and LENGTH sits beside them.
- **LENGTH** (1–64 steps): the effect stays on its slot over the following rows. Empty rows keep it running, and
  a new effect row replaces it.
- **RANDOM** (YES / NO) and **EVERY** (CYCLE or STEP): with YES the effect takes a newly drawn set of its own
  parameters, never the same draw twice in a row, while its mix stays as set. EVERY CYCLE draws each time the step
  loads; EVERY STEP draws on every step of its LENGTH. Small square in grid marks a RANDOM cell.
- **LFO:** SHAPE (OFF, SINE, TRIANGLE, RANDOM; OFF to begin with), HZ (0.05 to 12), DEPTH (up to a parameter's
  whole range), TARGETS (1 up to ALL of the parameters it may move) and a die: up or down on die draws a new
  LFO. The parameters it moves are named beneath. Small wave in grid marks a cell with an LFO.

LFO runs freely on its FX slot, so a step opens a window onto it rather than restarting it, and it runs for the
effect's whole LENGTH. It never moves anything that shifts or glides pitch (pitch, tuning, delay and buffer times,
speed, wow, flutter, vibrato, the frequency of a tuned resonator or comb), nor a level, feedback or switch,
because those would detune the track or run the effect away. STUTTER takes no LFO. An effect with fewer than three
parameters an LFO may move also gets its DRY/WET as a target.

An effect's deeper parameters belong to the column and are shared by its rows that use the same effect. They are
set by draws (below); there is no page for setting them one by one.

Effects with memory (reverbs, delays, granular, resonators) ring out on their own when they end or are replaced. No
effect can feed itself into a runaway: every insert stays within reach of a fading memory of its input, so tails
always die away.

<img src="assets/screens/fx-length.png" width="1024" height="768" alt="WAVEFOLD on FX 1 with its dry/wet mix and LENGTH of four rows" loading="lazy">

### Conditions

A condition A:B makes a parameter act on cycle A of every B cycles of its own column, from 1:1 to 8:8 (36 choices).
Shift moves eight choices at a time. While you dial a condition its value is shown large, named after its parameter
(`PAN CONDITION`, `FX 1 LENGTH CONDITION` and so on).

Every parameter of a step has its own condition, independent of the others. A parameter whose condition is not met
that cycle plays as if unset: a lock takes the track's value, LENGTH is one step, RANDOM is NO and LFO is off. No
note or effect plays when its own condition is not met.

INST and each MOD cell have one condition each. An inactive INST plays the track's default instrument, an inactive
OFFSET adds nothing, and an inactive TRANSPOSE leaves the transposition as it was on that cycle.

### MOD1 and MOD2

MOD1 and MOD2 are two independent modifier columns, each with its own length, clock, direction and conditions, and
each can hold every type. A MOD cell starts empty, and up / down on an empty cell makes an OFFSET. Cell's tabs
hold its values; its CONDITION is always on the last tab.

| Type | Tabs before CONDITION |
| --- | --- |
| OFFSET | TYPE / SEMITONES / REPEATS |
| TRANSPOSE | TYPE / SEMITONES / REPEATS |
| RANDOM | TYPE; TARGETS |
| SHUFFLE | TYPE / RECIPE; RHYTHM; TONE; SENDS |
| CHORD | TYPE / FORM / DEGREE |
| ARP | TYPE / MODE / REPEATS; ARP; NOTES |

**OFFSET** shifts only its own row's note.

**TRANSPOSE** shifts every note from its row to the end of the MOD column's cycle, or until the next TRANSPOSE
(`T+0` returns to written notes). Offsets are added on top, so `+02` under `T+1` plays three semitones up. Each
MOD cycle starts untransposed. In practice, a TRANSPOSE on step 1 transposes the whole sequence, one on step 9 only
what follows it, and a TRANSPOSE with condition 1:2 transposes every other cycle.

**REPEATS** (1–16, on OFFSET, TRANSPOSE and ARP): the cell waits for its condition's occurrence, plays that many
column cycles in a row, then rests the condition's full count before the next group. On 1:3, REPEATS 2 plays two
cycles and rests three (on, on, off, off, off); on 2:3 it first waits one cycle. REPEATS 1 is the plain condition.

**RANDOM** (`RND`) redraws parameters of its row's note each time it is applied. Its TARGETS tab chooses them: ANY
(default: one of NOTE, LENGTH, PAN, VOLUME and sends, drawn afresh each time) or up to three named
parameters, all redrawn each time. A random NOTE stays in the session's scale and root, within an octave of
written note.

**SHUFFLE** (`SHF`) breaks, shuffles and flams the NOTE column without writing anything into the steps. With its
condition met it holds from its row to the end of the MOD column's cycle, and a later SHUFFLE starts a new draw. On
step 1 with 4:4 it makes a fill every fourth cycle; on step 13 it breaks the last beat.

- **RECIPE** sets how steps are replayed: ANY (default: new recipe each time it starts, never the same
  twice running), AS WRITTEN, REPEAT (window of 1, 2, 4 or 8 steps), HALF TIME, DOUBLE, REVERSE (windows of 4 or
  8), CHOP (beats swapped, first in place), ROLL (as written, with rolling ratchets) and TRADE (another
  track's rhythm, steps, lengths and locks, played with this track's sound and notes).
- **RHYTHM**, **TONE** and **SENDS** hold depths, each OFF to 100 % in fives: how often and how far each step is
  varied. RHYTHM: RATCHET (2 to 4 strikes in the step), FLAM (soft grace strike 25 ms ahead), GAP (silent steps,
  never the first) and LENGTH. TONE: NOTE (octave leaps and notes of the scale within a fifth), TONE (one of three
  variations of the step's sound), PAN and VOLUME (accents on the beat). SENDS: throws on DELAY, REVERB, ABRASION,
  CORROSION and MODULATION.
- New cell starts with RATCHET 30 %, FLAM 20 % and VOLUME 30 %. Hold X on RECIPE or a depth to draw it anew.

**CHORD** plays its row's note as a triad of the session's scale, each note a voice of its own. Quality (major,
minor, diminished) comes from the scale. **FORM** is TRIAD, INV 1, INV 2, OPEN, OPEN INV 1, OPEN INV 2, SUS2, SUS4,
FOURTHS, FIFTHS, POWER, CLUSTER or LOW ROOT. **DEGREE** (I–VII) builds the chord on that degree of the scale above
the note. SHUFFLE ratchets and flams strike the whole chord.

**ARP**, its condition met, plays an arpeggio rooted on its row's note (or the track's last) for the NOTE's LENGTH.
A note written inside the span moves it, and a note-off ends it.

- **MODE:** UP, DOWN, UP DOWN, DOWN UP, UP DOWN + (ends twice), RANDOM (never the same note twice running),
  WALK, CONVERGE, DIVERGE, PINKY, THUMB, SKIP, STUTTER.
- **ARP** tab: RATE (1/4 to 4X notes a step), LENGTH (1–64 steps), RANGE (1–4 octaves), GATE.
- **NOTES** tab: FORM (note alone or any chord form), DENSITY (chance each note plays), OCT RND (chance
  of octave jump), BASS (every 2 to 8 notes, lowest an octave down).
- Arpeggio carries note's pan, volume and sends across its length.

**Two MOD columns on one row:** their OFFSETs add up, as do their TRANSPOSEs, and both RANDOMs draw. A track plays
one CHORD, one SHUFFLE and one ARP at a time; when both columns start one, MOD2's wins.

### Selecting rows

Hold **FUNC** and press **F1** or **F2** to extend a selection up or down from the cursor. Enter then edits all the
selected rows at once, ERASE clears them, and FUNC + hold X on INST varies only their instruments. Moving the
cursor up or down, or changing track or column, clears the selection.

<img src="assets/screens/selection.png" width="1024" height="768" alt="Several rows selected on pattern page" loading="lazy">

## Drawing at random

X is the generator everywhere in TRACKER. A draw writes into the column under the cursor and can be undone.

| To | Do this |
| --- | --- |
| RANDOMIZER page for this column (MODE, DENSITY) | Tap X; tap again to return |
| Draw column | Hold X |
| Draw NOTE with pan, volume, sends and condition for each parameter | Shift + hold X on NOTE |
| New sound for track's instrument, written on every INST row | Hold X on INST (overlay names it) |
| Choose family that new sound is drawn from (RECIPE) | Shift + right on INST |
| Random instrument slots per step | Shift + hold X on INST |
| Variation of each row's instrument, pitch kept | FUNC + hold X on INST |
| Draw FX column: effects, mixes and their parameters | Hold X on FX1 / FX2 |
| Same, with positive trigger conditions | Shift + hold X on FX1 / FX2 |
| While editing: new value for selected field (value or condition) | Tap X (Enter keeps it) |
| While editing: that field over whole column (rows that hold a note) | Shift + hold X |
| While editing FX cell: new parameters / new effect | Hold X / Shift + hold X |
| While editing FX cell's LFO: LFO for every FX step of column | Shift + hold X on LFO tab |

A NOTE draw never writes TIE rows: a note that sustains gets its LENGTH instead.

### RANDOMIZER page

Tap X to open it. Up / down choose row, left / right change it (Shift: ten at a time); hold X on this page
to draw and return.

- **MODE:** RANDOM (each generator places its events) or EUCLIDEAN (events spread as evenly as possible over
  column's steps, at a random rotation).
- **DENSITY:** exact share of active steps that receive an event; 45 % to begin with.

Both are kept per track and column, and saved with patterns.

### RECIPE

**Shift + right** on INST column lists the families of the track instrument's engine, with ANY first;
family in use is marked. Up / down move, left / right move a page at a time, Enter picks, Back closes. From then on
hold X on INST draws that instrument's new sounds from the chosen family only; ANY draws from all of them. A sound that comes out silent or hardly heard is drawn again.
Choice belongs to the instrument on its engine. It lasts while TRACKER is open and is not saved in sessions.

<img src="assets/screens/recipe.png" width="1024" height="768" alt="RECIPE: instrument's families, ANY first" loading="lazy">

### What the NOTE generator writes

The NOTE generator draws an idiom (ostinato, pedal point, drone, walk, lament, stab, call and answer, arpeggio,
spiral), a rhythm model (euclidean, metric, offbeat, cluster, scatter, anchored) and a register, always in the
session's root and scale. On a PERC track it writes a drum pattern on the kit's note map; on an FM DRUM track, or with one of MORPHINE's drums, a
one-voice rhythm around the recipe's pitch. Each start of the Brick draws from fresh entropy, so draws do not repeat
between sessions.

## Track settings (B)

Up / down select row, left / right change it (Shift: larger steps), F1 / F2 change track. B again returns to the
pattern.

- **INSTRUMENT:** track's default slot, 1–21. When FIZMO, JD-990 or MORPHINE lacks its files, a notice says so.
- **LENGTH:** 1–16 steps. Shortening keeps hidden notes.
- **CLOCK:** 1/8, 1/4, 1/2, 1X, 2X or 4X of session's sixteenth-note clock.
- **DIRECTION:** forward, reverse, ping-pong, pendulum, odd-even, rocking, cascade, pairs, blocks reverse, blocks
  retro, converge, diverge, double, stride, drunk, meander, shuffle, random or fragments.
- **VOLUME** and **PAN**.
- Sends, in chain order: **ABRASION**, **CORROSION**, **MODULATION**, **DELAY** and **REVERB**.
- **OUT:** channels the track plays on, a pair or single channel. Outputs are set in SPEAKERS tab of
  session settings (below); [manual](manual.html#speakers) explains both. A track off 1-2 keeps its share of
  the DELAY and REVERB and the output stage's gain on its own channels. When the compressor has a SIDECHAIN, its
  source track passes unducked there too. With LIFEBLOOD on, tracks keep their OUTs: an effect plays on the OUT
  of a track that feeds it.

<img src="assets/screens/track-settings.png" width="1024" height="768" alt="Track settings: instrument, length, clock, direction, volume, pan and sends" loading="lazy">

## Column settings (A)

LENGTH, CLOCK and DIRECTION for column under the cursor. Each starts at TRACK, which follows the track's
setting; a value of its own overrides it for that column only. Columns with the same length, clock and direction
stay in step. A or Enter returns to the pattern.

## Instruments

Each track has its own twenty-one instrument slots, one engine each, so editing a sound on one track never changes
another track.

| Slot | Engine | Character |
| --- | --- | --- |
| 01 | VAP | Analogue-style voice: 18 families (sub pressure, EBM bass, acid wound, mourning pad, noise wall, impact ...) |
| 02 | PERC | Drum kits in five characters (EBM, industrial, rhythmic noise, ritual, broken) |
| 03 | CHIP | 13 families: crush bass, zap hit, LFSR storm, dead bell ... |
| 04 | FIBER | Fiber firmware's engine: experimental, ambient and open patches |
| 05 | HIVE | Bigorna's seven-oscillator swarm |
| 06 | OP4 | Bigorna's four-operator, eight-algorithm FM |
| 07 | ANIMA | Six simulated fingers on band-limited tables, FM, grains, filters and tuned resonator (28 families) |
| 08 | RUSSOLO | Five banks: generative buffers, noisy textures, bit-address modes, logic oscillators (43 families) |
| 09 | BAY AREA | Wavefold and FM voice through low-pass gate, with resonators and reverb (54 families) |
| 10 | RESURGENT | Two-scene synthesiser: three oscillators per scene, filters, 12 LFOs (30 families) |
| 11 | CALIGULA | Eight oscillators in four interacting pairs, hyper-LFO, modulated delays and feedback (12 families) |
| 12 | FM DRUM | FM drum machine, with Bigorna's 27 drum recipes |
| 13 | OBRADOR | Tonitor's analogue polysynth voice: strings, brass, PWM pads, basses, sync leads, drones (20 families) |
| 14 | RINGS | Six resonator models, struck or bowed, chords, string machines (26 families) |
| 15 | PLAITS | Macro oscillator: 24 models through low-pass gate (47 families) |
| 16 | FIZMO | Ensoniq's transwaves, with their own effects (8 families). **Needs files you supply** |
| 17 | JD-990 | Roland's four tones of sampled waves, with their own effects (8 families). **Needs files you supply** |
| 18 | MORPHINE | Wavetable drums, with SYNTH and BASS for lines (72 recipes). **Needs a file you supply** |
| 19 | ACXEL | Additive synthesizer of 1987, on up to 128 cells (16 families) |
| 20 | GENDYN | Waves redrawn by chance each time they go round, with a pitch that holds (14 families) |
| 21 | STEAMPIPE | Steam blown into a pipe: flutes, reeds, plucked strings, bells, drums (15 families) |

How engines were ported, with sources and licences: [ENGINE-PORTS.md](app/docs/ENGINE-PORTS.md).

### Instruments 16 to 21

Three of them read files from the SD card, which Amalthea doesn't contain:

| Instrument | Folder | What goes there |
| --- | --- | --- |
| FIZMO | `AMALTHEA/FIZMO/` | [Two files](vault.html#fizmo) |
| JD-990 | `AMALTHEA/JD990/` | [Four ROMs](vault.html#jd-990), which can be obtained as dumps or read from your own JD-990 |
| MORPHINE | `AMALTHEA/MORPHINE/` | [`SystemCore.bin`](drumatic.html#morphine) |

Without its files an instrument is silent. Choosing it, in TRACK SETTINGS or in an INST cell, says what is missing: FIZMO NEEDS ITS TWO FILES, JD-990 NEEDS ITS FOUR FILES or
MORPHINE NEEDS ITS WAVES. RECIPE reads NO FILES or NO WAVES.

**FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE** play recipes of [VAULT](vault.html). Each track that uses one runs a whole synthesizer, so two tracks at most can have them, counting all five together. A
third is silent, and TRACKER says so. ACXEL, GENDYN and STEAMPIPE need no file.

- Hold X on INST draws another of its sounds. It is made beside the music, and the old one plays until it is ready.
- Chords, volume and sends work as on other instruments.
- A track plays one sound of these five at a time. Row variations and SHUFFLE's TONE leave it as it is.

**MORPHINE** plays on any number of tracks, all twelve at once if you want.

- C4 plays a drum as its recipe has it, and other notes tune it. A drum rings for as long as it does, whatever its LENGTH.
- SYNTH and BASS play the note written, or whole octaves from it, and hold it for its LENGTH.
- A new note cuts the last one. A CHORD has three voices.
- Hold X on INST draws another sound from any recipe, or from the one chosen in [RECIPE](#recipe). FUNC + hold X varies each row's, and pitch stays.
- Hold X on NOTE writes a rhythm for a drum, and a line for SYNTH and BASS.

Shift + hold X on INST draws from the first fifteen instruments, and from MORPHINE too once its file is on the card. It never draws FIZMO, JD-990, ACXEL, GENDYN or STEAMPIPE.

### Row variations

**FUNC + hold X** on INST gives every row that holds an instrument its own variation of that instrument's sound.
Family stays, and timbre, filter, envelopes, modulation and effect amounts are redrawn for that row. Pitch,
tuning, detune, FM ratios, glide, pitch envelopes and modulation, drum tuning and output level never change, so
the notes play exactly as written.

- Small square after the slot number marks a varied row.
- With rows selected, only those rows vary; while editing an INST cell, only that row.
- A track holds up to 16 distinct variations; later rows of a longer column reuse their instrument's.
- Hold X on INST draws a new sound and clears the column's variations. ERASE, or another instrument, clears a row's.
- Variations are saved with sessions and patterns.
- FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE have no row variations.

## Effects

FX columns offer these effects (same as FX RACK's slots and LIFEBLOOD's nodes). Every parameter is
shown in its real unit.

- **Drive and destruction:** WAVEFOLD, FUZZ, RECTIFY, AMP SIMULATOR, BIZTORTION, FRACTURE 2, CRAZY IVAN, BITMURDERER,
  LO-FI, CRUSHCLONE, CYANIDE, POLARIZER, ANGR, MULTIBAND DIST, DISINTEGRATE, BITGLITTER, PAFNUTY.
- **Filters and colour:** MULTIMODE FILTER, FREQUALIZER, COMBULATOR, RESONATOR, REZ SYNTH.
- **Time and space:** QDELAY, CHOWMATRIX, CLOUDSEED SPACE, CLOUDS GRANULAR, RINGS, BEADS, SOFTCUT, TRANSVERB.
- **Motion:** TREMOLO, ROTOR, FLANGER, PHASER, TREMOSQUARE, GATE SHAPER, CHOPPR, RING MOD, FREQ SHIFTER, WARPS.
- **Cuts, repeats and glitches:** STUTTER, OOPS, BUFFER OVERRIDE, LIVECUT, SUPATRIGGA, BEAT REPEAT, TIME SHAPER,
  JUMBLR, SCRUBBY, GLITCHLETS, SKIDDER, GLITCHSHIFTER, PITCHNASTY, AMALGAM, GEOMETER, REPSYCHO.
- **Spectral and voices:** BROKENFFT, TREEMONSTER, SMR, VOCODER, MDA VOCODER, TALKBOX.
- **RANDOM:** different effect each time it is drawn.

Rhythmic effects follow session tempo (or incoming MIDI clock) and realign on Start. INSERT FX tile of
the dashboard switches effects off and on for every track (see [Dashboard](#dashboard-shift-back)). Their sources,
licences and adaptations: [native effects](app/docs/NATIVE-EFFECTS.md), [ported inserts](app/docs/INSERT-PORTS.md),
[effects and references](app/docs/EFFECTS-AND-REFERENCES.md).

## Master effects (Shift + Y)

Every track sends into the master chain: **ABRASION** (band-weighted drive, clipping and folding), **CORROSION**
(bit-depth and sample-rate reduction), **MODULATION** (flanger and eight-stage phaser), **COMPRESSOR**, **DELAY**,
**REVERB** and **OUTPUT** with a stereo-linked limiter. The first three are fed by the tracks' sends of the same
name; DELAY and REVERB by theirs.

F1 / F2 choose the module, up / down a parameter, left / right change it (Shift: larger steps). Values are shown in
real units (Hz, ms, dB, ratio, note divisions). Shift + Y again, or Back, returns.

| Module | Parameters |
| --- | --- |
| ABRASION | DRIVE, CHARACTER, CROSSOVER, BODY, EDGE, FOLD, TONE, MIX |
| CORROSION | BIT CRUSH, RATE REDUCE, JITTER, ASYMMETRY, SLEW, TONE, DRIVE, MIX |
| MODULATION | FLANGE, PHASER, RATE, FEEDBACK, STEREO, COLOR, TONE, MIX |
| COMPRESSOR | COMPRESSOR (OFF / ON), PROFILE, THRESHOLD, RATIO, ATTACK, RELEASE, MAKEUP, MIX, SIDECHAIN, SOURCE |
| DELAY | SEND, TIME, FEEDBACK, TONE, MIX |
| REVERB | RETURN, DECAY, LOW TONE, HIGH TONE, PREDELAY, WIDTH, LOW FREQ, HIGH FREQ, MIX |
| OUTPUT LEVEL | LEVEL, BALANCE, CEILING, RELEASE, MIX |

**COMPRESSOR** is OFF in every new session. **PROFILE** sets THRESHOLD, RATIO, ATTACK, RELEASE and MAKEUP at once, and leaves MIX, SIDECHAIN and SOURCE
where they are. Turn one of those five and PROFILE reads CUSTOM. MAKEUP adds up to 18 dB after the compressor.

- **In every appliance:** GLUE, CLEAN, PUNCH, TIGHT, LEVEL and LOUD.
- **TRACKER's own:** CLASSIC, CLUB, JUNGLE, HOUSE, LO-FI and AMBIENT. CLASSIC is how TRACKER's compressor was set before build 274.

A session saved before build 274 opens with its compressor ON, at the values it had.

With COMPRESSOR and **SIDECHAIN** ON, the track chosen as **SOURCE** (1–12) drives the compressor's detector and passes unducked,
while the rest of the mix ducks on its hits. Tails ring out after Stop.

A new session's DELAY and REVERB start gentle: REVERB's RETURN at 35 with a decay of about three seconds,
DELAY's MIX at 45 with FEEDBACK at 40. A few percent of send is then a touch of space, not a wash. A session saved
before build 166 keeps its own master settings; if its reverb and delay drench the mix, turn their mixes down here.

<img src="assets/screens/master.png" width="1024" height="768" alt="Master effects page, values in real units" loading="lazy">

## Mixer (FUNC + Bank)

Twelve channels on two pages of six (F1 / F2 switch page), each with its level, meter, MUTE and SOLO. Left /
right choose channel and up / down row. Enter begins and ends an edit: level moves with up / down
(Shift: ten at a time), and any direction switches MUTE or SOLO. Several solos may be on at once, and mute wins over
solo. FUNC + Bank again, or Back, returns.

## LIFEBLOOD (Y)

**Y** opens [LIFEBLOOD](lifeblood.html) as a plug-in over the twelve tracks. Each track is an input, numbered down
the left edge, and enters as TRACKER plays it: after its own FX, level and pan, and silent while muted. Only
tracks that are heard get routed.

The controls on the field are LIFEBLOOD's own: X grows a network from tracks that sound, Y draws new parameters
for every node, A rewires, B starts and stops angiogenesis, Enter opens a node, and Play bypasses the network (the
dry tracks). TRACKER's Play works on every other page.

- Once Y has been pressed, the tracks play through the network on every TRACKER page until you leave TRACKER.
- Back or Home returns from LIFEBLOOD's inner pages to the field, and from the field to the pattern. Y opens it
  again.
- On LIFEBLOOD's pages, Bank opens its 64 snapshots (tap recalls, hold stores), Shift + Bank its settings, and
  FUNC + Bank TRACKER's mixer. It has no sessions of its own.
- Network's mix goes through TRACKER's master: DELAY and REVERB returns, master effects,
  sidechain and limiter. Tempo-synced effects follow TRACKER's tempo.
- Saving a TRACKER session saves the network, its settings and its snapshots with it, and loading the session brings
  them back. Loading a session saved without LIFEBLOOD switches it off.

## Patterns and sessions

**Bank** opens the 8 × 8 bank of the current session's 64 patterns; **Shift + Bank** opens the 8 × 8 bank of 64
sessions.

| To | Do this |
| --- | --- |
| Select slot | Cross |
| Load it | Tap Bank |
| Save into it | Hold Bank |
| Its settings | Enter |
| New, blank session (SESSIONS only) | Up from top row to **+** above slots, then Enter |

A `+` in a slot marks a saved slot and `!` a damaged one; the loaded slot is filled blue. Down from the bottom row
wraps to the top row. Back returns to pattern.

A pattern holds everything about the twelve tracks. While TRACKER plays, a pattern load waits (amber NEXT)
until the end of the current loop of the longest or shortest track, as SWITCH QUANTIZE says. A pattern's own
settings (Enter on its slot) are TEMPO (30–300 BPM), SCALE and ROOT NOTE, each following the session's value until
you set one; left / right change them.

A session holds its 64 patterns, its working state and defaults, and LIFEBLOOD's network when it is on. Saving is
atomic and checked, and nothing is ever written except when you save.

The **+** above session slots clears TRACKER to how it is after a restart: nothing playing, no session
loaded, LIFEBLOOD off. No saved session is touched. While cursor is on +, tap and hold of Bank do nothing.

### Session settings

Enter on a session slot opens them: **TEMPO** (10–300 BPM), **SCALE** (38 scales), **ROOT NOTE** and **SWITCH
QUANTIZE** (LONGEST TRACK or SHORTEST TRACK). Up / down choose row. Enter starts an edit, left / right change the
value, and Enter ends it. A returns to the session slots.

Right from SCALE or ROOT NOTE reaches the die beside them: Enter on the die, or hold X on any of the three, rolls a
new scale and root.

F1 / F2 switch between SESSION and **SPEAKERS**: each output's channel, and ALIGN.
[Manual](manual.html#speakers) explains it. SPEAKERS settings are saved with the session.

A session saved by build 286 does not open in an older build. Sessions saved by older builds open as before.

A session saved by build 192 or later holds 64 patterns and does not open in an older build. An older session opens
with its patterns in the first 32 slots.

<img src="assets/screens/session-settings.png" width="1024" height="768" alt="Session settings: tempo, scale and root note with die, and switch quantize" loading="lazy">

## Recording (Shift + A)

**Shift + A** arms [RECORDER](recorder.html) without leaving TRACKER. A red frame surrounds the screen, dim
while armed and solid while a take runs. Play starts a take on the first sample of the transport; after Stop the
take runs on until the tails have died away. Shift + A again disarms it.

The take is the output as heard. With + STEMS, each track holding notes gets a stem of its own, taken after its own
effects and before master effects. With LIFEBLOOD on, each stem is the track as it went into the network.

## Undo and redo

TRACKER remembers its last twenty changes, on every page. Hold **Shift**, then also hold **FUNC**: F1 and F2
light green. **F1** undoes last change and **F2** redoes it; keep both held to step further.

- Any change to sound or music is a step: draw, value changed, note written, track cleared or
  transposed, LIFEBLOOD network grown or snapshot recalled. A direction held on one value is a single step.
- Popup names what came back, with UNDO or REDO large beneath it. With nothing left it says NOTHING TO UNDO (or
  REDO).
- Play is never a step, and undo leaves what is playing as it is.
- Loading a session or starting a blank one begins a new history. Saving and loading are not steps.
- Order matters: Shift first, then FUNC, is undo. FUNC first, then Shift, is the way out of TRACKER.

<img src="assets/screens/tracker-undo.png" width="1024" height="768" alt="TRACKER with UNDO popup: INSTRUMENT 1 RANDOMIZED above large UNDO" loading="lazy">

## Dashboard (Shift + Back)

Five tiles: TRACK, MIXER, MASTER FX, INSERT FX and DEVICE. The cross chooses one and Enter opens it.

- **INSERT FX** lists the effects. Switching one off (Enter, or left) bypasses it on every track without deleting it,
  and keeps it out of the draws; right switches it on again. This is a device preference, kept apart from sessions.
- **DEVICE** has six rows (up / down): BRIGHTNESS and SCREEN OFF / POWER OFF (left / right), BLUETOOTH and WI-FI
  (Enter opens their pages), and FIND UPDATE (Enter looks for a newer build now; it needs Wi-Fi). Its title line
  shows the installed build and its release date.

## On Brick Pro

The Brick Pro's left stick is a DJ filter: turned like a knob, counter-clockwise is a low pass and clockwise a band
pass, then a high pass. Unlocked, it filters the whole of TRACKER. Clicking the left stick locks it to the track chosen. The track is filtered after its insert effects and before its sends. Click again to
unlock; leaving TRACKER unlocks it too. [Manual](manual.html#dj-filter) has details.
