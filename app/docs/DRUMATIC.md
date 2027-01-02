# DRUMATIC

An industrial drum machine of up to eight ROWS, shown left to right along the top line. A blank session shows one
row; the **+** at the far end of the top line adds the next (F2 past the last row reaches it, ENTER adds the row and
selects it), up to eight, after which the + is gone. The rows not shown yet are drawn with the kit but never play;
a row added joins with the kit's next role. A FOLLOW or LINK only answers rows that are shown (a row alone plays a
PATTERN of its own). Sessions saved before build 139 show all eight rows.

Each row plays its own drum machine, its ENGINE
(ROW SETTINGS, SOUND, first field; from build 137, before which one ENGINE served the whole session):

- **HOLOS** (the default): the row is a whole HOLOS rack;
- **BDSM**: the row is a percussion synthesizer after the Body Synths Metal Fetishist (see [BDSM](#bdsm) below);
- **GLEETCH**: the row is one part of Inear Display's Ephemere, an FM percussion synthesizer, on a Euclidean
  sequencer with glitches (see [GLEETCH](#gleetch) below);
- **NEURAL**: the row is a whole Audio Damage Axon 3: seven neurons in a network, each striking its own voice, so a
  single row plays a full pattern (see [NEURAL](#neural) below);
- **BYTEME** (from build 142): the row is NightRadio's Relic Waves, decoded from the app itself: a CODE makes twelve
  synthesized sounds, played on BITSTREAM, a sequencer that recalls a STATE of the sound on each step (see
  [BYTEME](#byteme) below);
- **MEKANOS** (from build 197): the row is a kit of up to six sounds on Mutable Instruments' macro oscillator (47
  models), struck by a sequencer of rules: a Markov walk through the loop, counters that listen to other rows, shaped rolls and per-step
  locks. It is built after the idea of the Spherical Sound Society's ONO-SENDAI and aimed at the music Autechre have
  made since Confield, and Richard Devine's (see [MEKANOS](#mekanos) below);
- **MORPHINE** (from build 285): the row is one wavetable drum voice of 22 structures, modeled after Sonicware's CyDrums (see
  [MORPHINE](#morphine) below);
- **THRIFTY**: the row is a kit of five voices that share one weak supply, so each hit changes what the next one sounds like
  (see [THRIFTY](#thrifty) below).

Each row keeps a patch of each engine, so switching back and forth loses nothing; switching to an engine the row never
played draws it a patch. Any mix is allowed: four NEURAL rows beside two HOLOS and two GLEETCH rows, for instance.
The rows, their mix, the LFOs, the transport, SNAPSHOTS, SESSIONS and LIFEBLOOD work the same way in all eight.

In HOLOS each row is a whole HOLOS rack:

- a SEQ that plays the rhythm (PATTERN, or FOLLOW, which answers another row);
- a drum VOICE (KICK, SNARE, HATS, CLAP, or a HOLOS voice played as a drum);
- processors and modulators, as in GRANOLA's HOLOS.

A delay inside a patch (TAPE, or a native effect that repeats) is the exception: at most about one drawn patch in
seven has one. The row's DELAY send (ROW SETTINGS, MIX) is the usual place for it, and it starts at 0. Patches already
saved keep what they hold.

DRUMATIC is the seventh appliance. It is the first icon on the second home page: press DOWN from the bottom row of page one.

## Rows and recipes

29 drum recipes cover eight roles:

| Role | Recipes |
|------|---------|
| KICK | PISTON, GABBER, SUBDUCT, RIVET |
| SNARE | FORGE, SHRAPNEL, CLAPTRAP, BREAKER |
| HATS | SWARF, TICKER, SPARKS, FILINGS |
| METAL | ANVIL, GIRDER, BELLTOWER, CHAINS |
| NOISE | WHITEOUT, STATIC FIELD, GRINDER, ZAPPER |
| PERC | TOMS, WOODWORK, CIRCUIT BENT |
| TEXTURE | TURBINE, PYLON, SMOKESTACK |
| PULSE | ACID BATH, DRILL, MAINS |

(The role of each recipe is set in `src/holos.cpp`.) The first kit draws one row of each role, in that order.

Rows can listen to each other:

- a FOLLOW SEQ answers another row's hits;
- a LINK modulator reads another row's signal.

The row plates show a cable between rows that listen to each other. A gesture for patching rows by hand is still to come; the owner will describe it.

## Controls

| Control | What it does |
|---------|--------------|
| X held | a new rhythm for the row (its SEQ drawn again) and the same sound, note and gate included, in every ENGINE: at least half of its hits move (drawn again until they do; a NEURAL row's voices weighted by how loud they are). A row that FOLLOWS answers another row, or answers otherwise (DELAY, EVERY, ECHO / INVERT) |
| SHIFT + X held | a new patch: a whole row from any drum recipe |
| FUNC + X held | a sharp variation in the row's tone; the rhythm is kept and the popup says VARIATION |
| SHIFT + B held | on the ROW page: the selected module's values drawn anew, its kind and every other module kept; the popup says RANDOM |
| F1 / F2 | the previous or next row; past the last row, the **+** |
| FUNC + F1 / F2 | undo / redo, thirty steps, on every page |
| ENTER on the + | one row more (up to eight) |
| PLAY | starts or stops this row |
| SHIFT + PLAY | starts or stops all rows |
| A | the LFO page (LFOS and MATRIX), as in GRANOLA: each row has its own four LFOs and its own MOD MATRIX. X held there draws only the tab shown (new LFOs, or a new MATRIX); the die draws both |
| SHIFT + A | arms the STUDIO recorder (as in GRANOLA and the TRACKER); again, disarms |
| FUNC + B | PERFORMANCE on / off (see below) |
| B | ROW SETTINGS, with three tabs (four on a MEKANOS row); SHIFT + F1 / F2 changes the tab |
| Y | LIFEBLOOD over the eight rows |
| FUNC + bottom-middle | the MIXER (LEVEL, MUTE, SOLO) |
| bottom-middle | SNAPSHOTS: tap recalls, hold stores |
| SHIFT + bottom-middle | SESSIONS: tap loads, hold saves |
| ENTER on SESSIONS | SESSION SETTINGS |
| + on SESSIONS (UP from the top row), ENTER | a new, blank session (as after a restart); leaving DRUMATIC and coming back does the same |

On the ROW page:

- SHIFT + arrows choose a module of the rack;
- UP / DOWN choose a knob, and LEFT / RIGHT turn it;
- ENTER swaps the module for another of its kind;
- SHIFT + B held draws the selected module's values anew (a SEQ keeps its tempo, a LINK the row it listens to).

ROW SETTINGS has three tabs:

- **SOUND:** RECIPE (ENTER draws the same recipe again), TUNE, FILTER, CUTOFF, RESONANCE.
- **ENGINE** (from build 198): only on a MEKANOS row, between SOUND and RHYTHM. It holds what belongs to the engine
  rather than to the row; see [MEKANOS](#mekanos).
- **RHYTHM:** this tab uses the TRACKER's track timing.
  - CLOCK: 1/8, 1/4, 1/2, 1X, 2X, 4X of the session tempo.
  - DIRECTION: the TRACKER's 19 walks; FORWARD is the default.
  - LENGTH: 3 to 32 steps.
  - SHIFT: rotates the pattern.
  - SWING: SESSION, or the row's own value.
  - LENGTH and SHIFT apply to a PATTERN only. A FOLLOW row shows FOLLOWS n.
  - The FEEL, in every engine (HOLOS from build 140, the others from 141). Every new rhythm (X held, a new row, a
    variation, SHIFT + B held on a rhythm section) is drawn within it, and changing it moves the rhythm playing:
    - **What a new rhythm is** (from build 274, `src/rhythm_shape.hpp`): a structured pattern, whatever its length or clock.
      The loop is cut into beats (four steps, three on a triplet clock; 7 steps are 4 + 3), and the beats go in pairs.
      Each kind of drum has its own figure: a kick stands on the one and on strong places, a snare answers between, hats
      keep an even stream, a texture takes long gaps, everything else a short motif. The same places come back in every
      pair, and the last pair may turn round. Which places, and the turn, are drawn anew each time. In NEURAL the neurons
      count neuron 1, each firing once in so many sixteenths, and start again every bar.
    - DENSITY: how much of the pattern plays, 40 % by default. It adds steps one by one in the figure's order. Its first
      half is slow: at 40 % a kick takes about 4 steps of 16, a snare 2, hats 8, a texture 1. At 60 % nearly half the
      steps play, at 80 % seven in ten, at 100 % all. A BYTEME row plays a whole break, so it thins
      sooner: at 40 % its kicks and snares are there and about half its hats. A clock faster than sixteenths does not make a row
      busier until DENSITY is high, and rolls and clusters are drawn only from 60 % up.
      - HOLOS: the PATTERN's DENSITY knob, fitted to the step. A FOLLOW answers one and a half times DENSITY of the
        other row's hits.
      - BDSM: SKIPS, fitted to the loop's own values. A CLOCK -> TRIGGER cable is removed, because it plays every step.
      - GLEETCH: PULSES. Past the first tries a new rhythm may take one pulse more or fewer, for a new figure.
      - NEURAL: the voices' average share of the pulses, reached by the thresholds (neuron 1's last, and never back to
        its old rate on X held), then the LIKELIHOODs.
      - MEKANOS and MORPHINE: HITS. The steps play by RANK, so a thinner pattern keeps its strongest hits.
      - THRIFTY: each voice's HITS, the same way. More hits also drain the supply more.
    - COMPLEXITY: how often a bar plays up, over a few steps, the same in every engine (src/rhythm_feel.hpp).
      - It may stop and start again, skip ahead, loop the last steps, rush (twice as fast) or drag (half as fast).
      - Now and then a step drops out (less often, one is added), and the fourth bar may get a fill.
      - 0 % plays the rhythm strictly, and is the default. It rises slowly: 20 % is about one bar in twenty, 50 % one in
        five. In HOLOS it is the PATTERN's CHAOS knob.
      - It is also how often a new rhythm is a loose one, drawn the way they all were before build 274: never at 0 %, half
        of them at 45 %, always from about 70 %.
    - RATCHETS: OFF (the default) or ON, with their share. ENTER switches them on or off; RIGHT from OFF switches
      them on. OFF means no hit ever repeats, fills included, whatever the knobs, macros or modulators say.
      - HOLOS: the PATTERN's RATCHET knob.
      - GLEETCH: RATCHET.
      - NEURAL: each neuron's RATCHET chance.
      - BDSM: new repeats inside the step (the Metal Fetishist has none of its own).
      - MEKANOS: ROLL, the odds that a step's roll plays. A RULE set to ROLL swaps the model instead.
      - MORPHINE and THRIFTY: repeats inside the step.
    - What COMPLEXITY drops or adds is learnt from the row (from build 276): each voice keeps what usually follows its last three steps, so a hit that
      always comes is rarely lost, and changes fall where the pattern goes both ways.
    - How hard hits are rises and falls smoothly over a few steps (`src/habits.hpp`). A bar's first beat never gives way, an accent hardly.
      Sessions saved before build 276 play every hit as hard as they did.
    - Sessions saved before build 274 open with DENSITY and COMPLEXITY moved to where they play as they did.
    - Sessions saved before build 140 load with COMPLEXITY 0 and RATCHETS ON at 0 %, so their rows play as they did.
- **MIX:** LEVEL, PAN, WIDTH, DELAY send, REVERB send, OUT (build 189: the channels the row plays on, docs/SPEAKERS.md).

SESSION SETTINGS has these tabs:

- TEMPO (master tempo, 10–300 BPM, plus SWING). A blank session draws its tempo between 120 and 300 BPM (from build
  198; 10 to 300 before), and a random ROOT and SCALE (build 141). When a row turns to MEKANOS and the tempo is below
  140, it is drawn again between 140 and 180 (a PARLIAMENT seat keeps the house tempo);
- DELAY;
- REVERB;
- COMP: the master compressor, off by default, with profiles ([COMPRESSOR.md](COMPRESSOR.md));
- SPEAKERS (build 189): every output there is and the channel it plays (docs/SPEAKERS.md).

The ROW page foot also shows the tempo.

## Performance

FUNC + B turns PERFORMANCE on and off; the badge top right says PERF and lights a disc for each button held.
While it is on, X, A, Y and B are played: they act while held, and stop the moment they are let go. Nothing
they do is kept, and leaving DRUMATIC ends PERFORMANCE. SHIFT + A still arms the recorder.

- **X held: SHUFFLE.** The rows trade their steps in pieces of half a beat, a beat or half a bar (chosen at
  each press). Each row plays another row's steps on its own sound; a kick keeps the bar's first piece. A row
  plate shows the number of the row whose steps it plays. Now and then a piece breaks: STUTTER, REPEAT, HALF
  or DOUBLE time, named at the foot. Now and then a row twists for a piece: a jump in pitch, a filter, a throw
  into the DELAY or REVERB, an accent, a gap at the end of the bar (the plate has a hazard frame). After
  DigiRust's BREAK and SHUFFLE and Bigorna's SHUFFLER. Let go, and every row is back on its own steps, on the
  beat. Borrowed steps are the source's PATTERN; the source rack's modulators stay home.
- **A held: WOBBLE.** Three to eight rows (the playing ones first) take one to three LFOs of their own, apart
  from the row LFOs, on tempo divisions: pan, width, cutoff, resonance, pitch, level (often a chop), the
  sends, the engine's macros. They fade in, and out when A is let go. A plate that wobbles carries a wave.
- **Y held: GATE.** The rows playing are muted and opened in rhythm, after DigiRust's GATE. The bar is cut into
  slices of a step, half a beat or a beat, shared by every row and never across a beat. Each press draws a feel
  (all sixteenths; sixteenths and eighths; broken, up to quarters) and how often the rows are open (40–65%). In
  every slice at least one row plays and at least one is muted; the kick plays the bar's first slice. A muted
  row's hits do not sound, but what already rings rings on. The gating repeats every bar. A shut row's plate
  has slats across it. A row playing alone is chopped.
- **B held: FREEZE.** The last beat, half beat or step (chosen at each press, on the grid) is caught and played
  over and over, in time, in place of the rows. The rows' sends go on into the DELAY and REVERB. The sequencers
  run on underneath, so letting go lands back on the beat. The row plates are framed in ice while it holds.
- All four can be held together or in turn. Each press draws anew.

## Keeping time

All eight rows run on one clock. Polymeters (lengths) and polyrhythms (triplet divisions, the row CLOCK) are welcome, but nothing runs free:

- **SEQ:** steps on the transport.
- **Row LFOs (A):** RATE is a division of the session tempo (4 BARS … 1/16, including 3/16 and triplets). The phase is locked to the bar.
- **Rack LFO and UNCERTAIN:** cycle on the same divisions; RATE reads as a division.
- **FUNCTION in CYCLE mode:** starts on the beat.
- **BOUNCE:** its output steps on the sixteenths.
- **TAPE:** its time was already a division.

A drawn PATTERN's length meets the bar: 8, 16, 32, 12, 24 or 4, and 3, 6, 12 or 24 on a triplet division. One draw in eight is any length of the recipe's range.

X held never repeats a rhythm. Each draw:

- places one to four steps of its own;
- on half the draws, drops one of the style's anchors;
- one draw in five, takes a style from outside the recipe;
- is drawn again if it would play the same steps.

Each row's REVERB send starts at 0, and a new draw keeps whatever the performer set.

## Stopping

PLAY (or SHIFT + PLAY) stops the SEQ, never the sound: the voice's release and every tail ring out (the rack's echoes, springs and rooms, and the master DELAY and REVERB). A row falls quiet once silent; a tail that never dies is let go after 20 s.

## Sessions and snapshots

- **Snapshots:** there are 64. Each holds the whole machine, every parameter of every engine of every row, shown or
  not:
  - each row's ENGINE and its patch in all four engines (the HOLOS rack, the BDSM voice and its loop, the GLEETCH part
    with its RANDOM ranges, the NEURAL network with every neuron and voice), its mix, LFOs, MOD MATRIX, RHYTHM, PLAY,
    MUTE and SOLO;
  - what a HOLOS rack's SEQ has made up while playing (a TURING register, a walk, the last degree), given back to the
    rack on recall (build 139);
  - the rows shown (build 139), the clock, the key, the effects, LIFEBLOOD's network and its BYPASS.

  Recalling one starts and stops the rows as they were; rows still playing keep their place on the clock. (A snapshot
  saved before build 131 leaves PLAY alone; one saved before build 139 shows all eight rows.) A test fills every
  field with values, stores, changes everything, recalls, and saves and loads the session, and fails on any field
  lost.
- **Loading a session** never starts or stops a row.
- **Sessions:** there are 64.
  - They live in `drumatic-session-slots/slot-NN.drumatic`, with LIFEBLOOD beside each one in `slot-NN.lifeblood`.
  - `tools/backup_sessions.py` backs them up.
- **STUDIO:** a recording takes the source DRUMATIC, with stems `row-01` … `row-08`.

## BDSM

BDSM follows the Metal Fetishist's reference manual (firmware 2.0), its settings quick-reference and Preset Book #1.
Each row is one monophonic digital voice:

```
NOISE ─┐                                   RANDOM STEP MOD ─► PITCH / NOISE / CUTOFF (or the MOD ASSIGN)
OSC ───┴─ MIXER ─ FILTER (driven LP/HP) ─ RUST/CORROSION (or an effect) ─ VOLUME (asymmetric clip) ─ out
 │PITCH ENV           │CUTOFF ENV                                          │VOLUME ENV
```

### The voice

| Control | What it does |
|---------|--------------|
| WAVE | SAW or SQUARE |
| PITCH | 30 to 1500 Hz: the lowest the oscillator plays; every modulation adds to it |
| PITCH DECAY, AMOUNT | the pitch envelope: a 1 ms rise, a fall of up to 3 s, up to +600 Hz |
| NOISE | crossfades the oscillator into white noise (or whatever a cable feeds the INPUT) |
| FILTER, CUTOFF, RESONANCE | LP or HP, with a fixed drive at its input; at full RESONANCE it sings on its own |
| CUTOFF DECAY, AMOUNT | the filter envelope: opens LP, closes HP |
| DECAY | the volume envelope (nothing sounds unless it is struck) |
| VOLUME | the level, and how hard it clips (asymmetrically) |
| EFFECT, MODE, AMOUNT, MIX | MENU 1: DISTORTION (CORROSION; RUST adds a downsampler), 2ND OSC (CORROSION -1 oct .. unison, RUST unison .. +1 oct), PHASER, FLANGER, CHORUS (CORROSION subtle, RUST intense; AMOUNT is the LFO's rate, a division of the tempo). MIX is TRIGGER + the knob on the instrument |

Every envelope is decay-only: a 1 ms rise, then an exponential fall to −60 dB in 2 ms (knob at minimum) to 3 s (at
maximum), with most of the knob's travel in the drums' range.

### The sequencer

There are no steps to write. Rhythms are found:

- **TEMPO**: the clock, a division of the session's sixteenths: /8, /4, /2, X1, X2, X4, X8. At X8 the clock runs at
  audio rate and a long DECAY turns a row into a drone. (The instrument's TEMPO knob does the same when it follows an
  external clock.) TEMPO is also the row's CLOCK on ROW SETTINGS' RHYTHM tab.
- **RANDOM SKIPS**: the chance a step is skipped.
- **RANDOM STEP MOD**: a random value each step, scaled by its knob, sent to PITCH (microtonal melodies, the PITCH knob
  the lowest note), NOISE (a different instrument on each step) or CUTOFF.
- **STEPS**: locks the two generators' values into a loop of OFF, 2, 4, 8, 10, 16 or 32 steps (ALT: OFF, 3, 5, 7, 12,
  18, 24). OFF lets them run free. A shorter loop throws its tail away; turning it longer again locks new steps there.
- A skipped step holds the last modulation, so a cable from CLOCK to TRIGGER repeats it there instead of resting.
- **MOD ASSIGN** (MENU 2) sends the CUTOFF switch position, and the CUTOFF input, to VOLUME DECAY, PITCH AMOUNT,
  CUTOFF AMOUNT, VOLUME or the EFFECT instead. The knob sets the least and the modulation the most (VOLUME: the
  other way round).

DIRECTION and SWING (the RHYTHM tab) work as in HOLOS: DIRECTION walks the loop, SWING delays the off steps at /2 and
X1.

### The patch bay

Two cables per row (CABLE 1, CABLE 2) take the self-patches of the manual and the Preset Book:

| Cable | Effect |
|-------|--------|
| CLOCK > TRIG | every step struck; the skips decide when the modulation changes |
| CLOCK > PITCH / NOISE / CUTOFF | a 5 ms pulse of modulation on every step |
| MOD > PITCH / NOISE / CUTOFF | the step modulation to a second destination |
| TRIG > PITCH / NOISE / CUTOFF | a pulse on every hit |
| CLOCK > INPUT | the clock's pulses replace the noise: NOISE crossfades the two oscillators |
| DEAD INPUT | a cable with nothing at the other end: NOISE fades to silence, leaving the filter's resonance |

A pulse is the interface's 5 V. PITCH follows 1 V per octave.

### Controls

The ROW page shows the selected row's panel in six sections: OSCILLATOR, FILTER, VOLUME and EFFECT above, SEQUENCER
and PATCH below. The DECAY knobs glow with their envelopes, and the loop runs round the STEPS knob.

| Control | What it does |
|---------|--------------|
| SHIFT + LEFT / RIGHT | the section before or after |
| SHIFT + UP / DOWN | the other row of sections |
| UP / DOWN | a control |
| LEFT / RIGHT | turns it |
| ENTER | the TRIGGER button: strikes the row, playing or not |
| X held | a new rhythm: new random values, and a new loop length and SKIPS now and then. It is never the same rhythm |
| SHIFT + X held | a new voice from any BDSM recipe |
| FUNC + X held | a sharp variation in the tone; the rhythm is kept |
| SHIFT + B held | the selected section drawn anew, the rest kept, within ranges that always sound: OSCILLATOR, FILTER (never shut), VOLUME (never a click, never quiet), EFFECT, SEQUENCER (always another rhythm: STEPS, SKIPS, STEP MOD, its destination, TEMPO), PATCH (none, one or two cables, MOD ASSIGN, the ALT lengths) |

ROW SETTINGS' SOUND tab draws BDSM's recipes. The RHYTHM tab's CLOCK, LENGTH and SHIFT become TEMPO, STEPS and SKIPS.
The MOD MATRIX's nine MACROS move PITCH, PITCH AMOUNT, NOISE, CUTOFF, RESONANCE, CUTOFF AMOUNT, DECAY, the effect's
AMOUNT and STEP MOD.

A kick stands higher than the other drums, and a bright drum lower (build 274): at the same measured level a hat or a clap
sounds far louder than a kick. A row whose sound runs dense and loud (a drone, a wall of noise) has its level trimmed: down quickly, up slowly. A
hit never touches it.

### Recipes

51 recipes cover the eight roles. The first kit draws one of each role, in order. Those marked with a page follow
that page of Preset Book #1; those marked "after" start from a book page and take it somewhere else. The others are
ours: they follow the manual's suggestions (the kick, the click, the resonant melody, the drone, the kick and noise
taking turns, the clock fed into the INPUT, the dead cable) or widen the palette with the menu effects, MOD ASSIGN,
the ALT lengths and the self-patches.

| Role | Recipes |
|------|---------|
| KICK | IRON LUNG (book 1, KICK & NOISE), RUSTED HEART (book 4, RESONANT KICK), DEEP ROD, PILEDRIVER, KICK & STATIC (after book 1: kick and noise taking turns), SLEDGE (the step modulation on DECAY), SUBSONIC (7 ALT steps, the modulation on PITCH AMOUNT, chorus) |
| SNARE | SPLINTER, SCRAPE, BRANDING IRON, RIVET GUN (flanger), CORRODED SNARE (after book 6), SHEET METAL (2ND OSC, TRIG > CUTOFF) |
| HATS | SWARF, TICKER, CHIPPED (book 10, 8-BIT NOISE), SPARKS (rust, X2), SHAKER CAN (phaser, 12 ALT steps, the modulation on VOLUME), OPEN GRATE (flanger, the modulation on DECAY) |
| METAL | ANVIL CHORUS, BRIDGE CABLE, BELL FOUNDRY, CHAIN LINK (TRIG > PITCH, 18 ALT steps), SCRAPYARD BELL (chorus, the modulation on the EFFECT), GONG FACTORY (phaser, /2) |
| NOISE | WALL OF HISS (book 3, HARSH NOISE WALL), SEIZURE (book 6, IBUPROFEN 600mg), BLOWN FUSE (book 7, ELECTRIC FAILURE), RADIO GHOST (after book 7: flanger, CLOCK > CUTOFF), STATIC STORM (after book 3, rusted), GRINDER (CLOCK > PITCH, X4) |
| PERC | FUSE WIRE (book 8, TICKING TIME-BOMB), GEARBOX (book 11, COMPLEX RHYTHM), CLICKWORK, TIN DRUM, POWER STATION (phaser, 5 ALT steps), TELEGRAPH (after book 8) |
| TEXTURE | FALLING SKY (book 9, PULLED FROM THE SKY), DETONATOR (book 12, EXPLOSIONS), FURNACE DRONE, SINGING WIRE, FEEDBACK HALL (a dead cable, the resonance through a flanger), COLLAPSE (after book 12), ENGINE ROOM (CLOCK > INPUT at X8) |
| PULSE | ACID BILE (book 2, ACID REFLUX), TREADMILL (book 5, REPETITIVE BASSLINE), MICROTONE, BILE DUCT (after book 2), CONVEYOR (after book 5), PISTON (phaser, X2), DRIP FEED (microtonal, flanger) |

The book's knob positions were read from its drawings, so they are close, not exact. The book itself says each unit
reads them a little differently.

Left out from the instrument: the MIDI input and its channel menu, the external clock and its options (the session's
clock is always the clock), and the line input (only the self-patches feed it).

### The code

- The voice, its controls and recipes: `src/bdsm.{hpp,cpp}` and `src/bdsm_dsp.cpp`.
- The voice is a fixed-size struct with no allocation. Envelopes, oscillators and the filter run per frame in a
  handful of multiplies. The exp and tan for the envelopes' falls, the pitch and the filter are worked out every 16
  frames.
- A voice costs about 3 to 5 µs per 256-frame block on the Mac; the eight-row kit about 0.4 % of a core.

## GLEETCH

GLEETCH follows Inear Display's Ephemere (v1.6: its user guide and the plug-in's own behaviour), the successor of
their Bref. Ephemere is Bref's engine grown up, so GLEETCH takes Ephemere's design and keeps Bref's kick as one of its
recipes. Each row is one Ephemere part:

```
MOD (sine) ──FM──► CARRIER (sine) ── FILTER (LP / HP / BP / NOTCH) ── × AMP ENV ── DRIVE ── LEVEL ── out
 ▲ └ FEED: MODE 1 the carrier's sine, MODE 2 the modulator's        ▲ PITCH ENV          ▲ ENV: the pitch envelope (+)
   fed back into the modulator's pitch                              (DEPTH, LOOP)          or the amp envelope (-)
```

Ephemere's factory sounds are not used: no preset is copied. The recipes take their ranges from what each kind of
factory sound tends to do (how low a kick's carrier sits, how far a hat's filter opens), and draw anew inside them.

### The voice

| Control | What it does |
|---------|--------------|
| CARRIER, MOD | the two sines, 20 to 3000 Hz. With TUNED on, a note (0 to 127) and FINE (±100 cents) each |
| FM | how far the modulator swings the carrier, up to 3 kHz |
| FEEDBACK, MODE | a sine fed back into the modulator's pitch: MODE 1 the carrier's, MODE 2 the modulator's own |
| CUTOFF, RESO, MODE | a resonant filter, 40 Hz to 18 kHz: LP, HP, BP or NOTCH |
| ENV | opens the cutoff with the pitch envelope (right of centre) or the amp envelope (left) |
| ATT, REL, A SNAP, R SNAP | the amp envelope: a rise of 1 to 500 ms, a fall of 1 ms to 2 s, each with its curve |
| PITCH REL, SNAP, DEPTH, LOOP | the pitch envelope: a fall of 1 to 250 ms from DEPTH above the carrier. LOOP restarts it every REL |
| DRIVE | up to ×100 into a soft clip |
| LEVEL | −70 to +12 dB |
| TRIG | TRIG PROB: the share of hits that play |
| RAND | RANDOM VELOCITY: takes some of each hit away |
| VELO | VELOCITY TRACK: lets accents and ghosts be heard |
| POLY | MONO (each hit cuts the last) or POLY (four voices; the tails overlap) |

As in Ephemere, a new hit restarts the sines and the envelopes but keeps the filter and the feedback where the last
hit left them.

**RANDOM ranges.** Sixteen knobs (the Hz or notes, cents, FM, FEEDBACK, CUTOFF, RESO, ENV, the four amp envelope
knobs, the three pitch envelope knobs and DRIVE) have Ephemere's RANDOM range under them: −100 % to +100 %. On every
hit the knob moves by a share of that range, upward (+) or downward (−), drawn anew for each hit. The snaps can reach
40 and the pitch release 2 s this way, as in Ephemere. A thin bar under the knob shows the range.

### The sequencer

Ephemere has none. GLEETCH's is Euclidean:

- **STEPS** (2 to 32), **PULSES** spread as evenly as the steps allow, **ROTATE**, **ACCENTS** spread over the pulses.
- **CLOCK**: 1/4, 1/8, 1/16, 1/16T, 1/32, 1/32T or 1/64 of the session tempo.
- **GLITCH**: ROLLS (the chance a pulse becomes a ratchet), RATE (X2, X3, X4, or X2-X8 drawn), GHOST (quiet notes
  between the pulses), JUMP (a pitch jump of an octave, a fifth or a fourth), MUTATE.
- Nothing runs free. Each hit's draws (its ranges, its TRIG PROB, its glitches, its random velocity) are tied to its
  place in the loop, so the loop repeats as it is. MUTATE lets that share of the hits draw again on every pass.

ROW SETTINGS' RHYTHM tab shows CLOCK, STEPS (as LENGTH) and ROTATE (as SHIFT). DIRECTION and SWING work as in HOLOS.

### Controls

The ROW page shows the row's panel in seven sections: OSC, FILTER, AMP ENV and PITCH ENV above, OUT, RHYTHM and
GLITCH below. The RELEASE knobs glow with their envelopes, and the loop runs round a ring in RHYTHM.

| Control | What it does |
|---------|--------------|
| SHIFT + LEFT / RIGHT | the section before or after |
| SHIFT + UP / DOWN | the other row of sections |
| UP / DOWN | a control |
| LEFT / RIGHT | turns it |
| FUNC + LEFT / RIGHT | the knob's RANDOM range, 5 % a click (NO RANGE on a control without one) |
| ENTER | strikes the row, playing or not |
| X held | a new rhythm, never the same one |
| SHIFT + X held | a new part from any GLEETCH recipe |
| FUNC + X held | a variation in the tone; the rhythm is kept |
| SHIFT + B held | the selected section drawn anew, the rest kept. OSC, FILTER, AMP ENV and PITCH ENV roll Ephemere's die (every knob anywhere along its own range, the ranges kept). OUT stays audible. RHYTHM always gives another rhythm; GLITCH new glitches |

The MOD MATRIX's nine MACROS move PITCH, MOD, FM, FEEDBACK, CUTOFF, FILTER ENV, RELEASE, DRIVE and GLITCH. In
TUNED mode PITCH and MOD move the notes by up to an octave.

A row whose sound runs dense and loud has its level trimmed: down quickly, up slowly.

### Recipes

48 recipes, six per role. The first kit draws one of each role, in order.

| Role | Recipes |
|------|---------|
| KICK | THUMP, BREF KICK (Bref's kick generator), NOTCH KICK, DRIVEN KICK, LOOP KICK, BROKEN FOUR |
| SNARE | FM SNARE, RIMSHOT, BITE, GHOST NOTES, SHATTER, CLAP LOOP |
| HATS | TICK, SIZZLE, SPRAY, OPEN HAT, CHIP HAT, SHAKER |
| METAL | CLANG, BELLWORK, GIRDER, RING MOD, ANVIL, CHIME LOOP |
| NOISE | STATIC, SHORTWAVE, BITCRUSH, HISS GATE, DATA BURST, WHITE FLASH |
| PERC | FM TOM, BLIP, WOODBLOCK, CONGA, CLAVE, STEPPER |
| TEXTURE | DRIFT, FOG HORN, GLASS RAIN, SCANNER, MACHINE ROOM, STATIC CLOUD |
| PULSE | FM BASS, ACID GLEETCH, ARP BLIPS, RUBBER, TRIPLET WIRE, CHIRP LINE |

### The code

- The part, its controls and recipes: `src/gleetch.{hpp,cpp}` and `src/gleetch_dsp.cpp`.
- The voice is a fixed-size struct with no allocation. The amp envelope is worked out every 16 frames and
  interpolated. The pitch envelope runs per frame with a fast power. The filter's tan is a rational approximation,
  recomputed per frame only while its envelope moves.
- A part costs at most about 14 µs per block on the Mac; the eight-row kit about 0.6 % of a core.

## NEURAL

NEURAL follows Audio Damage's Axon 3 (its manual, its tooltips, and the plug-in's own preset format, read for the
ranges and laws of its controls). A NEURAL row is a whole Axon: seven neurons, each with its own voice. No factory
sound is copied; the recipes draw inside the ranges each kind of factory voice tends to use.

### The network

- Neuron 1 hears the clock: one pulse per step of the row's CLOCK.
- Each neuron counts the pulses it hears. When the count goes past its THRESHOLD (0–16) it fires: it strikes its
  voice, sends a pulse to every neuron listening to it, and its count goes back to 0. Pulses that arrive together all
  count.
- OFFSET is where the count starts after a reset. RESET (ROW SETTINGS, RHYTHM; Axon's SEQ RESET) is NEVER or every
  1, 2, 4 or 8 bars.
- The network has no loops: a connection that would make one is refused (NO LOOPS).
- Per neuron: LIKELIHOOD (whether the voice sounds; the pulse goes on regardless), VELOCITY and VEL RAND, and a
  RATCHET with its own likelihood, SIZE (1/8 to 4 steps) and REPEATS (0–8).
- Every chance belongs to its place in the bar, so a pattern repeats unless the network or a threshold changes.
- ROW SETTINGS, RHYTHM: CLOCK, RESET, THRESHOLDS (every threshold but neuron 1's, one up or one down: sparser or
  denser), SHIFT (pulses counted at each reset, 0–63: the pattern moved along) and SWING.

### The voice

As Axon's: a sine or rounded triangle carrier, phase-modulated by a sine at a RATIO (0.25–6) under its own MOD
envelope; a bipolar BEND envelope on the pitch; the OSC envelope (attack up to 25 ms). Every envelope has a DECAY
(10 ms – 2 s) and a SHAPE (−1 to 1). TIMBRE X folds the wave, TIMBRE Y crushes it. A KLIK (tone and level). The
noise is six square waves in a metallic stack (606 / 808, pitch ±12) mixed with white noise, with its own envelope.
OSC / NOISE balance, the ROUTE (noise only, or both) through an LP / BP / HP filter whose cutoff a source moves (noise
envelope, bend envelope, or the oscillator). TUNE in Hz or in NOTES (then snapped to the session's key).

The voices talk to each other: each has an FM OUT and IN and an AM OUT and IN, so a voice can modulate another in the
network's rhythm. Each has LEVEL, PAN, SEND (to the DELAY), MUTE and SOLO.

### Controls

The ROW page shows the network on the left (neuron 1 in the middle, 2 to 7 round it, the connections with a lamp at
the listening end, each neuron's threshold as marks round it with the count lit, a flash as it fires) and the
selected neuron's sections on the right: NET, TRIG, OSC, ENV, KLIK, VCF, MIX.

| Control | Does |
|---------|------|
| SHIFT + LEFT / RIGHT | the section |
| SHIFT + UP / DOWN | the neuron (and its voice) |
| UP / DOWN | on NET: the target neuron; elsewhere: a control |
| LEFT / RIGHT | on NET: RIGHT connects the target (it listens to the selected neuron), LEFT cuts; elsewhere: turn the control |
| ENTER | on NET: connect or cut; elsewhere: strike the neuron's voice |
| X held | a new network and thresholds (never the same rhythm); the voices kept |
| SHIFT + X held | a whole new row from any NEURAL recipe |
| X held | a new network; neuron 1 (the one that hears the clock and drives the rest) always takes another rate (from build 139) |
| FUNC + X held | a variation: the voices moved, the network kept |
| SHIFT + B held | the section drawn anew for the selected neuron (on NET: a new network) |

The LFO macros on a NEURAL row: PITCH, FM, BEND, DECAY, NOISE, CUTOFF, RESONANCE, TIMBRE, LIKELIHOOD.

### Recipes

14 recipes, each a kit of seven voices on a network of its own style: BASIC NET, HOUSE SYNAPSE, POLYRHYTHM MILL,
CASCADE, RANDOM CORTEX, CRICKETS, PENTATONIC NET, DUB SYNAPSE, MACHINE TALK, BROKEN BEAT, IRON LATTICE, NERVE STORM,
TOM CIRCUIT, ACID NEURON. As in Axon's NETWORK randomizer, a drawn network makes about a third of the possible
connections, and every neuron can be reached from the clock.

### The code

- The network, the controls and the recipes: `src/neural.{hpp,cpp}`; the voices and the clock: `src/neural_dsp.cpp`.
- Fixed-size state, no allocation. The seven voices run together, frame by frame. Envelopes are worked out every 16
  frames and interpolated; the filter is a TPT state-variable filter with a rational tan; the sine is a polynomial.
- When the transport jumps, the counts are worked out again from the last reset, so a pattern is always where the
  bar says it is.
- Eight NEURAL rows (56 voices) cost about 0.8 % of a core on the Mac.

## BYTEME

BYTEME is NightRadio's Relic Waves (the Mac app), taken apart and rebuilt. Relic Waves is pure synthesis: no
samples. Its Pixilang bytecode and SunVox project were decoded into a written specification
([BYTEME-DECODE.md](BYTEME-DECODE.md)). A BYTEME row is one Relic Waves.

### The sound

- **The CODE** is eight hex digits. From it, each of the twelve pads (Relic's keyboard, C to B) generates its own
  sound with Relic's own random generator (seed = code + pad × 343).
- **ALGORITHM** is FRACTAL (a Mandelbrot sweep), SPECTRUM (an inverse FFT of a fractal used as magnitudes), FM, or
  RANDOM (Relic's default: 1 in 9 fractal, 4 in 9 spectrum, 4 in 9 FM, drawn per pad).
- After generation, each sound goes through Relic's own stages: combs, FM, AM, D-passes, differentiation,
  normalisation, and a crossfade or ping-pong loop search, ending in 16-bit samples.
- The generator matches Relic Waves bit for bit. The tests hold 48 of the app's own sounds (code 1234ABCD, every
  algorithm), and every sample matches.
- **The pads play** as Relic's SunVox sampler does: spline interpolation, the instrument's envelope on SunVox's tick
  clock, fadeout, vibrato and the 32-sample anticlick.
- **The row's chain** is a DC blocker, then VOLUME, then a sin() saturator.
- **The RELIC FX bus** is Relic's reverb branch (mono, vibrato, 170 ms predelay, EQ, a freeverb) and its XEcho (three
  echoes panned by their own LFOs, EQ, a sweeping notch), with a sin() on the returns.
  - One bus serves every BYTEME row. Each row sends to it, and the return goes back into the rows' lanes in
    proportion to what each sent, so LIFEBLOOD and the STUDIO stems hear it.
  - The bus's REVERB and ECHO follow the loudest STATE playing, so the STATES sequence the room too.
- **Building the sounds.** A worker thread makes the twelve sounds off the audio thread, in about 5 ms on the Mac.
  Pads whose code is unchanged are reused. A row keeps playing its last sounds until the new ones are ready, then
  fades into them.
- **SOUND** holds Relic's own controls: ALGORITHM, VOLUME (50 %), TRANSPOSE and STEREO (50 %).

### BITSTREAM

Relic Waves has no sequencer. BITSTREAM chops breaks, the way IDM, drill'n'bass and breakcore edit them (build 143;
build 142's step scorer was too linear).

1. **The break.** Each loop starts as a whole break:
   - the GROOVE's kicks and snares, from 16 skeletons: BREAK, JUNGLE, 2-STEP, HALFTIME, FOOTWORK, DEMBOW, BROKEN,
     DRILL, ELECTRO, SKIP, LIMP, SEVENS, CLAVE, SHUFFLE, STOMP, SCATTER;
   - a hat layer on a lattice of the draw's: eighths, off-beat sixteenths, dotted eighths across the bar, off-beat
     eighths, or 3-3-2;
   - the sixteenths in between, where the GENERATOR's bits are strongest (SHIFT register, cellular-automaton RULE or
     BYTE formula);
   - ghost kicks and snares, a 32nd pickup into the snare, and glitches.

   DENSITY sets how much of the break plays. Even at 100 % the gaps between hits vary.
2. **The slices.** The loop is cut into slices of one to four steps. Each slice plays a piece of the break:
   - its own piece (the first slice always does, so the one stays put);
   - another piece, most often one starting on a snare or a kick (CUT). A slice played backwards also comes from CUT;
   - its piece faster or slower (SPLIT): ×2 for 32nds, ×1.5 and ×3 for triplet feels, ×½ to stretch it.
3. **The phrase.** Each pass re-edits some slices (EVOLVE), and the phrase's last pass ends in a fill. LOOP (1 to 32
   passes) starts the phrase over, so nothing runs free.
4. **Rolls.** With RATCHETS on, a slice's last hit can run into a drill roll. With RATCHETS off (the default) there
   are none.

**STATES.** Each hit recalls one of eight STATES: PAD, PITCH, LEVEL, ENVELOPE (Relic's slider, 2 % by default), GATE,
PAN, REVERB and ECHO. The SOURCE says which:

- ROLE (the default): kicks take the lowest-pitched STATES, snares the middle ones, hats the highest, and fills climb;
- STEPS: each step's own;
- BITS: the generator's bits;
- CHAIN: a Markov chain from one STATE to the next;
- GRAY: a Gray-code counter.

WANDER moves the STATE now and then. A step can LOCK its own STATE, whatever the SOURCE says. A step with GLIDE glides
into its STATE instead of snapping, and the pads still sounding glide with it.

**Timing.** STEPS (2–32) and ROTATE are the RHYTHM tab's LENGTH and SHIFT. CLOCK, DIRECTION and SWING are the row's
own. COMPLEXITY drops a hit now and then, or fills an empty step.

### Controls

The ROW page has five sections:

- **CODE**: the code and the twelve pads, each pictured by its waveform. A pad lights as it plays, and a locked pad
  has a yellow corner.
- **SOUND**.
- **BITS**: GENERATOR, GROOVE, SPLIT, CUT, EVOLVE, LOOP.
- **STATES**: the eight STATES as glyphs, each in its own colour. The column's height is the LEVEL, the dot is the
  PITCH, and the tail is ENVELOPE and GATE. The chosen STATE's eight values are shown beneath.
- **STEPS**: SOURCE, WANDER, and the loop as the pass plays it, each step in the colour of the STATE it recalls,
  accents tall. A yellow bar under a step means LOCK, and a stroke over it means GLIDE.

| Control | Does |
|---------|------|
| SHIFT + LEFT / RIGHT | the section |
| SHIFT + UP / DOWN | the pad (from any section) |
| UP / DOWN | the control |
| LEFT / RIGHT | turn it. On CODE: RIGHT is Relic's NEXT (mostly the next code, now and then a leap), LEFT goes back through the codes played. On LOCK: the pad keeps the code it has now (Relic's lock) |
| ENTER | strike the selected pad |
| X held | a new rhythm (at least half the hits move); the sounds and STATES kept |
| SHIFT + X held | a whole new row from any BYTEME recipe |
| FUNC + X held | a variation: the STATES and the sound moved, the rhythm kept |
| SHIFT + B held | the section drawn anew (on CODE: a new code) |

The LFO macros on a BYTEME row are PITCH, LEVEL, ENVELOPE, GATE, PAN, REVERB, ECHO, EVOLVE and STATE.

### Recipes

There are 16 recipes, two per role: BIT KICK, FM THUMP, FRACTAL SNAP, SPECTRAL CRACK, BYTE HATS, SHIFT TICKS, RELIC
METAL, RING CODE, RULE 30 NOISE, FOLDED STATIC, CODE PERC, GRAY BLIPS, PING-PONG DUST, LONG RELIC, BYTE PULSE and
CHAIN BASS. Relic Waves has no presets, so the recipes only steer the draws: the ALGORITHM, the GENERATOR and SOURCE,
and the STATES' ranges.

### The code

- **Files:**
  - the controls, the recipes and BITSTREAM: `src/byteme.{hpp,cpp}`;
  - the generator and the worker: `src/byteme_gen.cpp`, built with `-ffp-contract=off`, since bit-exactness needs
    float32 throughout with sin and cos taken in double and rounded;
  - the samplers and the RELIC FX bus: `src/byteme_dsp.cpp`;
  - the reference generator: `tools/byteme/refgen.py`;
  - tests: `tests/byteme_tests.cpp`.
- **Cost on the Mac:** a pass is worked out once per pass, not per step. Eight BYTEME rows (96 sounds) cost about
  0.7 % of a core, and a twelve-pad kit takes about 5 ms to make.

## MEKANOS

A MEKANOS row is a kit and a sequencer in one, after the idea of the Spherical Sound Society's ONO-SENDAI: up to six
sounds on Mutable Instruments' Braids, each step playing one of them with its own model, decay, pitch decay, TIMBRE and
COLOR. The ONO-SENDAI's RANDOM picks one of 128 fixed patterns. MEKANOS draws every pattern anew, and its sequencer decides as it
plays, following what Autechre and Richard Devine have said about their own ways of working:

- rules, not dice: every decision comes from a chaos seeded by the pattern, so a pattern plays the same each time the
  transport starts, and snapshots and undo keep it;
- a sequencer that walks a network of permitted jumps instead of a straight line (Autechre's 16 × 16 transition matrix,
  as Emiliano Pennisi rebuilt it in his AE Machine);
- rows that listen to each other ("if that snare plays that roll three times, then I'll do this");
- one hit at a time, a ball bouncing off different surfaces;
- rolls that speed up or slow down, each hit a step in pitch;
- values that move together: a shorter hit is a brighter one;
- the locks read when a hit starts, and a model per step.

### The kit

- **Up to six sounds** (build 198). Each has its own MODEL, NOTE, FINE, TIMBRE, COLOR, LEVEL and its own envelope:
  ATTACK, DECAY, PITCH DECAY, PITCH TIME, BITS and RATE. SOUND on the VOICE section chooses which one the VOICE and
  ENVELOPE knobs show and turn.
- **Each step plays one sound of the kit**, and its locks belong to that sound. On RHYTHM's ring each lamp has its
  sound's colour.
- **Two voices.** A hit takes the quieter, so a long sound (a drone, a pad, a bowl) rings on under the hits after it.
- **VOICES** (the ENGINE tab): OFF, each step plays its own sound; KIT, by CHANCE a step plays another sound of the kit;
  ALL, by CHANCE another sound on any of the 47 models. The choice comes from the pattern's chaos, so it repeats as the
  pattern does. Two ways of working follow: a kit on one row, the sounds moving between the steps, or a row per sound,
  layer on layer, with VOICES OFF.
- **BENT** (the ENGINE tab): a distortion on the row's sum, after Sinevibes' Malfunction (`src/bent_dsp.{hpp,cpp}`).
  It is part of the engine, not a module, and written so other engines can use it later.
  - A circuit-bent filter run at four times the rate, a gate and a level;
  - MODE A or B, two ways the circuit bends;
  - BEND (its frequency) and RESONANCE;
  - CUTOFF: a filter after it (OFF, LP, HP, BP, NOTCH, PEAK), 1 to 4 stages;
  - two LFOs, one on BEND and one on the filter, 15 shapes, synced to the tempo;
  - MIX, dry to wet.
  BENT chooses OFF or one of 24 presets: LOW WOBBLE, CORRODED, CURSED, PLAIN, WUB, TORTURE, FLIP, CRUNCH, KICK MUNCH,
  TURNTABLE, PHASER, SERPENT, PUNCH, SANDPAPER, RISING, TAKEOFF, SHAKE, SMACK, STAIRS, STEP BENDER, RUPTURE, TORN,
  ETCHING, WARP. Choosing one sets all its values. MODE, BEND, RESONANCE, CUTOFF and MIX then turn them.

### The ENGINE tab

On a MEKANOS row, ROW SETTINGS shows ENGINE between SOUND and RHYTHM: VOICES, CHANCE, BENT, MODE, BEND, RESONANCE,
CUTOFF and MIX. CHANCE is dim with VOICES OFF, and BENT's knobs are dim with BENT OFF.

### The voice

- **The oscillator** is Braids' own code (MIT, `third_party/braids`), all 47 models from CSAW to DATA. Braids' tables
  are made for 96 kHz, so it runs at 88.2 kHz (twice 44.1), tuned up 1.467 semitones to stay in pitch, and a 23-tap
  half-band filter brings it down to 44.1 kHz. Its controls are set every twelve frames.
- **The struck models** (PLUCK, BELL, DRUM, KICK, SNARE) are struck on each hit. The others sound through the
  amplitude envelope.
- **The amplitude envelope:** ATTACK (0 to 2 s on a curve, so the first half stays short; 0 to 60 ms before build 198) starts from wherever the envelope stands, so a hit on a hit never
  clicks. DECAY (6 ms to 4 s) is exponential, down 80 dB at its end. The gain follows the envelope a sixteenth of the
  way each frame, as the ONO-SENDAI's does.
- **The pitch envelope:** PITCH DECAY (up to 30 semitones up or down) falls back to the note over PITCH TIME (2 ms to
  1.2 s).
- **BITS** (16 down to 4) and **RATE** (a hold, 44 kHz down to 4 kHz), then LEVEL. The two voices are summed, BENT
  bends the sum when it is on, and a soft saturation ends the row.
- **LFO A** moves TIMBRE and **LFO B** moves COLOR: SINE, TRIANGLE, RAMP, SQUARE, S+H or DRIFT, at a division of the
  tempo. They are read when a hit starts.

### The sequencer

- **The steps.** Up to 32 (STEPS), turned by ROTATE. Each step has:
  - a RANK: the HITS lowest ranks play, so DENSITY thins a pattern from the top and its bones stay;
  - an accent;
  - its EXITS: the steps CHAIN may jump to from there;
  - a ROLL (its number of hits) and a NUDGE, a push later off the grid (NUDGE on RHYTHM sets how far, up to half a step);
  - its SOUND, one of the kit;
  - its locks: MODEL, NOTE (an interval from its sound's), DECAY, PITCH DECAY, TIMBRE and COLOR.
- **The pointer.** At each step it moves on by one (back by one when REVERSED). By CHAIN's odds it jumps instead to
  one of the step's EXITS, or anywhere if the step has none. A CROSS lane set to ADDRESS pushes it.
- **DIRECTION** (the RHYTHM tab): anything but forward starts the pointer backwards.
- **CLOCK** is a ratio of the tempo: 1/2X, 2/3X, 3/4X, 1X, 5/4X, 4/3X, 3/2X or 2X. Rows at different ratios, and odd
  lengths such as 13 or 15 steps, slide against each other and meet again.
- **YIELD.** A hit within YIELD (up to 60 ms) of another row's hit is left out.
- **MUTATE.** At each turn of the loop it may move one hit, add or take one exit, or change one step's model. Now and
  then the loop goes home again, so the changes come and go round a fixed pattern.
- **CHAOS** sets the logistic map behind every decision: lower is closer to a cycle, higher is wilder.
- **The RULE** counts the hits of a row (WHEN: another row, or SELF). At COUNT (2 to 16) it does one thing:
  - SWAP: another model;
  - MUTE: a loop of silence;
  - RESTART: back to the first step;
  - REVERSE: the pointer turns round;
  - SHORT: a loop of short hits;
  - OCTAVE: a loop an octave up;
  - ROLL: the next hit rolls (with RATCHETS off it swaps the model instead).
- **ROLLS.** A roll's hits come ROLL SPEED apart (16 to 48 a second). CURVE multiplies each gap by 0.75 to 1.33, so
  the roll speeds up like a ball coming to rest, or slows down. Each hit is ROLL PITCH on from the last (up to an
  octave, up or down over the roll), with TIMBRE opening as it goes. No roll plays with RATCHETS off.
- **CROSS.** Two lanes. Each takes the contour of a row (FROM, itself included) into PITCH, TIMBRE, COLOR, DECAY,
  MODEL, ADDRESS, LEVEL or CRUSH, by DEPTH, either way. PITCH, TIMBRE, COLOR, LEVEL and CRUSH move all the time;
  DECAY and MODEL are read when a hit starts. The cables over the rows show who listens to whom.
- **COMPLEXITY** plays up a bar now and then, as in every engine.

### Controls

The ROW page has seven sections. VOICE, ENVELOPE, LFO and CROSS are above. RHYTHM, ROLLS and LOGIC are below. RHYTHM
shows the loop as a ring of lamps round the STEPS knob, each lamp in its model's colour (orange analog, blue digital,
green physical, violet noise and particles), accents and rolls big, the pointer white. LOGIC lights a lamp for each
hit the RULE has counted.

| Control | Does |
|---------|------|
| SHIFT + LEFT / RIGHT | the section |
| SHIFT + UP / DOWN | the other row of sections |
| UP / DOWN | the control |
| LEFT / RIGHT | turn it |
| FUNC + LEFT / RIGHT | on MODEL, NOTE, TIMBRE, COLOR, DECAY or PITCH DECAY: the step playing takes its own value (the ONO-SENDAI's REC). The sound's knob is kept |
| FUNC + ENTER | that control's locks cleared from every step |
| ENTER | TRIGGER (the sound SOUND shows) |
| X held | a new rhythm (at least half the hits move); the sound kept |
| SHIFT + X held | a whole new row from any MEKANOS recipe |
| FUNC + X held | a variation: the tone moved, the rhythm kept |
| SHIFT + B held | the section drawn anew |

STEPS, ROTATE and CLOCK are also the RHYTHM tab's LENGTH, SHIFT and CLOCK. The LFO macros on a MEKANOS row are
TIMBRE, COLOR, NOTE, DECAY, PITCH DECAY, CRUSH, CROSS, CHAIN and MUTATE.

### Recipes

There are 64 recipes, eight per role, all MEKANOS's own (the first forty from build 197, kits since build 198):

- KICK: CRANKCASE, FLYWHEEL, BALLAST, SUMP, GOVERNOR, PISTON, FORGE, RAM;
- SNARE: SHEAR PIN, ESCAPEMENT, SPRAG, DETENT, COTTER, RATCHET, SPRING PIN, LATCH;
- HATS: SPROCKET, PAWL, SWASH, BURR, KNURL, TIMING CHAIN, STROBE, FERRULE;
- METAL: TAPPET, CAMSHAFT, BUSHING, GIMBAL, ARMATURE, CRANKPIN, PULLEY, BEARING;
- NOISE: SPARK GAP, COMMUTATOR, ARC, BRUSHGEAR, SLAG, SHORT CIRCUIT, STATIC, FUSE;
- PERC: CLEVIS, TOGGLE, LINKAGE, CLUTCH, ROCKER, TAPPING, ROTOR, DOWEL;
- TEXTURE: DRIVETRAIN, BELLOWS, GEARTRAIN, CARDAN, MAINSPRING, FURNACE, DYNAMO, BOILER;
- PULSE: SOLENOID, RELAY, STEPPER, SERVO, ACTUATOR, OSCILLATOR, TREADLE, ESCAPE WHEEL.

A recipe steers a draw but holds no pattern. It sets:

- **the kit:** four to six kinds of sound, the first the row's own. There are twenty kinds: KICK, SUB, SNARE, CRACK,
  HAT, CLICK, METAL, ZAP, BLIP, PLUCK, BASS, DRONE, PAD, STAB, GRAIN, VOX, GLITCH, TOM, BOWL and SWEEP. Each kind
  has its models, its range of note, TIMBRE, COLOR, DECAY and pitch envelope, its attack (long for DRONE and PAD), its
  odds of crushing, and its place in the rhythm;
- **the bones of the rhythm:**
  - ANCHOR: a plain figure for the role, one hit flexed a step;
  - EUCLID: a Euclidean spread, one hit moved;
  - BOUNCE: clusters whose gaps shrink or grow;
  - SCATTER: a sparse walk that seldom puts two hits side by side;
- how often the loop keeps 16 steps;
- the odds of rolls, chains, MUTATE, CROSS and the RULE;
- the odds that BENT is on (one of its presets, BEND and MIX moved a little), and that VOICES is KIT or ALL.

The sounds go to the steps by the order they play in. The strongest steps on the beat take the anchors (KICK, SUB,
BASS), the next the accents (SNARE, CRACK, STAB, TOM), the rest the fills (HAT, CLICK, METAL, ZAP, BLIP, PLUCK, GRAIN,
VOX, GLITCH), a fill kept a few steps running. One or two steps sure to play take a long sound (DRONE, PAD, BOWL,
SWEEP) that rings under the rest. Each step then gets its own touch on its sound: decay, TIMBRE and COLOR drawn
together from its energy (a shorter hit is a brighter one), now and then another note or another model of its kind.

DENSITY plays more of a MEKANOS loop than one sound would: at 40 % about a third of the steps, half of them for hats.

CROSS and the RULE listen to the rows next to the row drawn. SHIFT + B held on VOICE or ENVELOPE draws every sound of
the kit anew in its kind.

### The code

- **Files:**
  - the controls, the recipes and the draws: `src/mekanos.{hpp,cpp}`;
  - BENT: `src/bent_dsp.{hpp,cpp}` and its presets, `src/bent_presets.inc`;
  - the voice and the sequencer: `src/mekanos_dsp.cpp`;
  - Braids at 88.2 kHz and its half-band filter: `src/mekanos_osc.{hpp,cpp}`;
  - Braids itself: `third_party/braids` (MIT, unchanged);
  - tests: `tests/drumatic_tests.cpp`.
- **What it holds:** a MEKANOS row is saved as `mekanos k` (and `snapmekanos s k` in a snapshot): recipe, seed, the
  controls, each step's eleven values, then (from build 198) `kit` with the sounds, `sounds` with each step's sound,
  and `bent` with its preset and every value. A row saved before build 198 loads as a kit of one sound.

## MORPHINE

A MORPHINE row (from build 285) is one voice modeled after Sonicware's CyDrums, its sound engine translated from the unit's
own program. 22 structures: kicks, snares, hats, cymbals, rim, clap, toms, cowbell, percussion, SYNTH and BASS. Each scans
one or two wavetables while it sounds. How close it is, structure by structure, is in
[docs/research/cydrums](research/cydrums/README.md).

**It needs its waves:** `SystemCore.bin`, from CyDrums' own card (`CyDrums/System`), in `AMALTHEA/MORPHINE/` on the SD
card. They are read once, into 64 MB of memory, when a row or a TRACKER track first plays MORPHINE. Without them the row is silent and its panel
says so; PARLIAMENT then draws its DRUMATIC seats another engine.

### The panel

Ten parts as pictures, the chosen one's controls large beneath. A part the structure lacks is dark, and passed over.

- **WAVE 1, WAVE 2:** which of 64 tables, and how it is scanned: START, END, SPEED, CURVE, and sixteen ways through it.
- **BODY:** STRUCTURE, NOTE, and what that structure alone has.
- **NOISE, TICK:** five noises and ten clicks at the start of a hit.
- **AMP:** VOLUME, ATTACK, DECAY, BREAK (the level where RELEASE takes over), RELEASE, SHAPE, DISTORTION.
- **FILTER, FILTER ENV:** low, high and band pass, two shelves and a peak, with an envelope.
- **VELOCITY:** how hard a hit is moves two values, each from a threshold up.
- **ENVELOPE:** one more envelope, on any value.
- **RHYTHM:** STEPS, HITS, ROTATE, CLOCK, GATE (how long SYNTH and BASS hold a note).

| Control | Does |
|---------|------|
| SHIFT + LEFT / RIGHT | the part |
| SHIFT + UP / DOWN | the part above or below |
| UP / DOWN | the control |
| LEFT / RIGHT | turn it |
| ENTER | TRIGGER |
| X held | a new rhythm (at least half the hits move); the sound kept |
| SHIFT + X held | a whole new row from any MORPHINE recipe |
| FUNC + X held | a variation: the sound moved, the rhythm kept |
| SHIFT + B held | the part drawn anew |

STEPS, ROTATE and CLOCK are also the RHYTHM tab's LENGTH, SHIFT and CLOCK. The LFO macros on a MORPHINE row are WAVE, WAVE
SPEED, NOTE, DECAY, SWEEP, NOISE, TICK, CUTOFF and DISTORTION. SYNTH and BASS play in the session's key.

### Recipes

There are 72, nine per role:

- KICK: BLACKOUT, HEAVY LIDS, SANDMAN, KNOCKOUT, LAUDANUM, DEAD WEIGHT, UNDERTOW, BEDROCK, ANVIL;
- SNARE: COLD SNAP, TOURNIQUET, GAUZE, SCALPEL, SLAP, SHIVER, PAPER GOWN, LINT, WAKE UP;
- HATS: PINS, DRIP, EYELASH, NEEDLES, PHIAL, TICKING, STERILE, INHALE, POWDER;
- METAL: BEDPAN, SILVER NITRATE, GURNEY, BELL JAR, MERCURY, FORCEPS, TRAY, COPPER DOSE, SPOON;
- NOISE: APPLAUSE, COUGH, COTTON, CRUMBS, HISS, VAPOUR, FEVER, SEDIMENT, BREATH;
- PERC: KNUCKLES, PILL BOX, THIMBLE, MORTAR, PESTLE, KNEE JERK, CAPSULE, BONE SAW, REFLEX;
- TEXTURE: POPPY FIELD, LETHE, HAZE, IRON LUNG, SLOW DRIP, ANAESTHESIA, SOMNUS, DEEP SLEEP, FOG BANK;
- PULSE: HEARTBEAT, THETA, DOSAGE, SLEEPWALKER, MONITOR, REM, NARCOTIC, TWITCH, LUCID.

A recipe names a structure, its waves and the ranges of what matters to it; the rest is drawn within what suits that
structure. Each draw then plays one hit to itself and sets VOLUME, so recipes of a role are equally loud. No draw puts
velocity or the envelope on pitch.

### In TRACKER

Instrument 18, MORPHINE (from build 286). Its sound is a recipe and a draw of it, both from the instrument's seed. TRACKER does the
sequencing: a row's own loop, steps, clock and gate stay in DRUMATIC.

- **Notes:** C4 plays a drum as its recipe has it; other notes tune it. SYNTH and BASS play the note written, or whole octaves from it.
  Their second wave is moved to the nearest whole or half multiple of the first, so it brings no third of its own into the key.
- **Length:** a drum rings as long as it does. SYNTH and BASS are let go when their note ends.
- **A new note cuts the last one** inside the voice, as on a DRUMATIC row. CHORD has three voices.
- **Velocity** is MORPHINE's own: notes from MIDI, and the softer strikes of a ratchet or a flam, change the sound as the recipe says.
- **Draws:**
  - X held on INST: another sound, of any recipe, or of the one chosen in RECIPE (SHIFT + RIGHT).
  - FUNC + X held on INST: each row's own variation. The pitch stays.
  - SHIFT + X held on INST: MORPHINE is among the instruments drawn once its waves are on the card.
  - X held on NOTE: a rhythm for a drum, a line for SYNTH and BASS.
- **Tracks:** all twelve at once. A voice costs what one of PLAITS does and needs no memory of its own beyond a voice's, so there is no limit.
- **The waves** are DRUMATIC's, the same 64 MB, read once for both. Without them it is silent: choosing it says MORPHINE NEEDS ITS
  WAVES, and its family reads NO WAVES. When they are read while a song plays, it joins in.
- **Sessions** are AMAL40. Older ones load as they were; older versions of Amalthea don't read new ones.

Cost, on a Mac core: 0.15 to 0.3% a voice, below 1% at worst. On the Brick it is not measured yet. It is as loud as FM DRUM.

### The code

- **Files:**
  - the controls, the recipes and the draws: `src/morphine.{hpp,cpp}`, `src/morphine_ground.inc`;
  - the voices, at 32 kHz in blocks of 64: `src/morphine/*.hpp`;
  - the clock, the waves and the way up to 44.1 kHz: `src/morphine_dsp.cpp` (compiled without fast math, or it is no longer exact);
  - tests: `tests/morphine_tests.cpp`, `tests/drumatic_tests.cpp`. They make waves of their own (`tests/morphine_waves.hpp`), or
    use the real ones where `MORPHINE_WAVES` names their folder. In TRACKER: `src/tracker_morphine.{hpp,cpp}`, `tests/tracker_morphine_tests.cpp`.
- **What it holds:** `morphine k` (and `snapmorphine s k` in a snapshot): recipe, seed, 118 values, then each step's rank, note and
  accent. An older build does not know the engine.

## THRIFTY

A THRIFTY row is a kit: KICK, HAT, SNARE, BLIP and BASS, each with a loop of its own. All five drink from one SUPPLY. A heavy
kick leaves less for the hat after it, which thins out, loses some of its six oscillators or does not speak at all; a gap lets
the supply fill again, and the next hit is whole. So the rhythm shapes the sound of the kit. It is a rule, not chance: the same
loop sounds the same each time round once the supply has settled.

The sequencer's step is that of Neutral Labs' Scrooge: GATE, POKE, TILT, MELT and CHOP make its curve in the same eight-bit
sums, 2500 times a second, checked against its own program; TIME and CHANCE are its TIME and PROB. The voices, and the supply they share, are Amalthea's own. They are not
Scrooge's circuit and do not claim to sound like it.

### The panel

The SUPPLY is a tank that empties and fills as the kit plays, with a mark at its lowest of late. Beside it each voice shows the
curve of its step, the volts it is getting and its loop. The chosen one's controls are large beneath.

- **SUPPLY:**
  - THRIFT: how slowly it fills again. 0 is as good as a strong supply; at 96 it takes a third of a second, at 127 a second.
  - TANK: how much it holds. A small one drops at once, a large one sags slowly.
  - SPREAD: how far the steps of a loop differ from each other in GATE, TILT and MELT.
  - CLOCK (1/2X to 2X) and VOLUME.
- **Each voice:**
  - ON, TUNE (semitones), LEVEL, and THIRST: how much it takes from the supply. At LEVEL 0 a voice is not heard and still drinks.
  - A colour of its own: BODY (KICK), METAL (HAT), RATTLE (SNARE), FLUTTER (BLIP), BITE (BASS).
  - GATE: how long. TILT: falling, flat (127) or rising. POKE: how many volts it asks for. MELT: the curve breaks up. CHOP: it
    is switched on and off; low values are a buzz, high ones repeats.
  - STEPS, HITS, ROTATE: its loop. TIME: how late in the step it plays. CHANCE: how often a hit is played at all.

| Control | Does |
|---------|------|
| SHIFT + LEFT / RIGHT | the SUPPLY, or the voice |
| UP / DOWN | the control |
| SHIFT + UP / DOWN | the line of controls above or below |
| LEFT / RIGHT | turn it |
| ENTER | TRIGGER: the voice chosen (on SUPPLY, the kick) |
| X held | a new rhythm (at least half the hits move); the sounds kept |
| SHIFT + X held | a whole new row from any THRIFTY recipe |
| FUNC + X held | a variation: the sounds and the supply moved, the rhythm kept |
| SHIFT + B held | the SUPPLY, or the voice, drawn anew |

On the RHYTHM tab STEPS and ROTATE move all five loops at once. The LFO macros are THRIFT, TANK, TUNE, GATE, POKE, TILT, MELT,
COLOUR and THIRST. BASS and BLIP play in the session's key; no voice glides.

### Recipes

There are 45. A KICK recipe is a whole kit, so the first row of a session is one; the others leave room for the rows beside them.

- KICK: POOR HOUSE, LAST COIN, PENNY PINCHER, COLD RADIATOR, CANDLE END, DRIPPING TAP, BREADLINE, SHORT CHANGE, LEAN YEARS,
  PAWN SHOP, METER RUNNING, RED LETTER, TWO SHILLINGS, TIGHT FIST;
- SNARE: RATTLE TIN, THIN WALL, DRY CUPBOARD, PAPER BAG, WET COAL;
- HATS: LOOSE CHANGE, CHAIN PURSE, NICKEL, TIN ROOF, MOTH WINGS;
- METAL: RADIATOR PIPE, GATE HINGE, COAL SCUTTLE, SPOON DRAWER;
- NOISE: BAD WIRE, DAMP SOCKET, BROWNOUT, FUSE BOX;
- PERC: COUNTING FRAME, WOODEN LEG, DOOR KNOCKER, MATCHBOX, CLOGS;
- TEXTURE: FOG MONEY, LONG WINTER, FLICKERING LAMP, EMPTY SAFE;
- PULSE: NIGHT WATCH, DEBT COLLECTOR, TREADMILL, GAS METER.

Each draw plays itself once and sets VOLUME, so that recipes are about as loud as their role asks.

### The code

- **Files:** the circuit `src/thrifty_kit.hpp` (needs nothing else of Amalthea); the controls, recipes and draws
  `src/thrifty.{hpp,cpp}`; the clock `src/thrifty_dsp.cpp`; tests `tests/thrifty_tests.cpp`, `tests/drumatic_tests.cpp`.
- **The circuit:** seventeen Schmitt trigger oscillators, whose thresholds close in as their volts fall until they stall. Each is
  tuned so that its pitch where it stalls is its pitch at ten volts. Squares with rounded corners at 88.2 kHz; volts every four frames.
- **What it holds:** `thrifty k` (and `snapthrifty s k` in a snapshot): recipe, seed, the row's 5 values, then each voice's 15 and its
  32 steps (rank, note, GATE, TILT, MELT, accent). An older build does not know the engine.
- No files on the SD card.
- It is also a SOURCE of GRANOLA ([GRANOLA.md](GRANOLA.md), THRIFTY).

## The audio

The rows run in two passes (in BDSM every row is in the first) on two worker threads:

1. Rows that listen to no other row.
2. The rest. They read the first pass's signals, which are double-buffered.

CLOCK scales each row's tempo from transport frame 0, so the divisions stay in phase. DIRECTION drives the PATTERN through `walk.h`, the TRACKER's walks.

The audio chain follows GRANOLA's: filter, LFOs and matrix, compressor, shared delay and reverb buses, limiter.

From build 189, DRUMATIC plays on an OUTBOX 8 and Bluetooth speakers through SPEAKERS and each row's OUT (docs/SPEAKERS.md). Rows stay on their OUTs with LIFEBLOOD on.

Code:

- `src/drumatic*.{hpp,cpp}`;
- the drum kinds in `src/holos*.cpp`;
- tests in `tests/drumatic_tests.cpp`.
