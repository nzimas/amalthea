# DRUMATIC

DRUMATIC is an industrial drum machine of up to eight rows. Each row is a whole drum voice with its own sequencer, and rows can follow and modulate each other. Rows sit side by side along the top of the screen as plates, and the selected row's panel fills the rest.

Each row plays one of eight drum machines, its ENGINE: HOLOS, BDSM, GLEETCH, NEURAL, BYTEME, MEKANOS, MORPHINE or THRIFTY. MORPHINE needs [a file you supply](#file-it-needs); the others need nothing. Any mix is allowed, for instance four NEURAL rows beside two HOLOS and two GLEETCH rows. Rows, their mix, LFOs, transport, snapshots, sessions and LIFEBLOOD work the same way whatever the engine.

<img src="assets/screens/drumatic.png" width="1024" height="768" alt="DRUMATIC: eight drum rows as plates above one row's rack of modules and patch cables" loading="lazy">

## Opening and leaving

DRUMATIC is the first icon of the second home page: press down from bottom row of the first page, then **Enter**.

It always opens blank and stopped, with one row. A blank session starts at a random tempo between 120 and 300 BPM, in random root and scale. A row turned to MEKANOS lifts a tempo below 140 to a new one between 140 and 180. Nothing of a previous visit is kept, and nothing is saved unless you save it.

To leave, hold **FUNC** first, then also hold **Shift**. The reverse order is undo, described at the end. Prompt asks CANCEL / OK; OK then asks SAVE BEFORE EXIT?, NO / YES. YES saves into loaded session slot, or an empty one if the session has none, and returns home; NO discards workspace.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In DRUMATIC |
| --- | --- | --- |
| D-pad | Cross | Choose control; change its value |
| Start | Enter | Strike row, or engine's own action |
| Menu | Play | Start or stop row |
| Select | Bank | Snapshots; with Shift, sessions; with FUNC, mixer |
| L1 | Shift | Hold for sections, larger steps and other gestures |
| R1 | FUNC | Hold for variations and PERFORMANCE |
| L2 | Back | Return to row |
| R2 | Home | Return to row |
| F1 / F2 | F1 / F2 | Previous / next row |
| X, Y, A, B | X, Y, A, B | Random draws, LIFEBLOOD, LFO page, ROW SETTINGS |

"Hold" means 0.8 s unless stated otherwise. A held button acts once, and letting it go does not act again.

## Rows

A blank session shows one row. The **+** at far end of top line adds the next row of the kit: F2 past the last row reaches it, and Enter adds row and selects it. Rows can be added up to eight, after which + is gone. A row on its own plays a pattern of its own rather than following a row that isn't there. Sessions saved before build 139 show all eight rows.

<img src="assets/screens/drumatic-rows-one.png" width="1024" height="768" alt="Blank DRUMATIC session: one row and + to add the next" loading="lazy">

Recipes cover eight roles: KICK, SNARE, HATS, METAL, NOISE, PERC, TEXTURE and PULSE. The first kit draws one row of each role, in that order, so rows you add arrive in that order too.

**ENGINE** is the first row of ROW SETTINGS, SOUND tab; left / right change it. Each row keeps a patch of each engine, so switching back and forth loses nothing. Switching to an engine the row has never played draws it a patch. Sessions saved before build 137, when one ENGINE served the whole session, keep that engine on every row.

A MEKANOS row has a fourth tab in ROW SETTINGS, ENGINE, between SOUND and RHYTHM.

<img src="assets/screens/drumatic-row-engine.png" width="1024" height="768" alt="ROW SETTINGS, SOUND: ENGINE set to BYTEME, then RECIPE, TUNE, FILTER, CUTOFF and RESONANCE" loading="lazy">

## Controls

| To | Do this |
| --- | --- |
| Previous / next row | F1 / F2 |
| Add row (up to eight) | F2 past last row, to **+**, then Enter |
| Start / stop this row | Play |
| Start / stop all rows | Shift + Play |
| New rhythm for row, sound kept (at least half its hits move) | Hold X |
| New patch: new sound and new rhythm, from any recipe of its engine | Shift + hold X |
| Variation in row's tone, rhythm kept (popup says VARIATION) | FUNC + hold X |
| Selected module or section drawn anew, rest of row kept (popup says RANDOM) | Shift + hold B, on row page |
| ROW SETTINGS | B |
| LFO page | A |
| LIFEBLOOD over rows | Y |
| PERFORMANCE on / off | FUNC + B |
| Arm / disarm recorder | Shift + A |
| Snapshots / sessions / mixer | Bank / Shift + Bank / FUNC + Bank |

The three X gestures work on row page and in ROW SETTINGS.

Shift + hold B keeps what makes the module itself. A HOLOS module keeps its kind (SEQ keeps its tempo, LINK the row it listens to). A BDSM, GLEETCH, NEURAL, BYTEME, MEKANOS, MORPHINE or THRIFTY section draws within ranges that always sound, and a rhythm section always gives another rhythm.

## HOLOS

HOLOS is the default engine. Each row is a whole HOLOS rack, as on a GRANOLA HOLOS track:

- SEQ that plays the rhythm: PATTERN, or FOLLOW, which answers another row's hits;
- drum VOICE: KICK, SNARE, HATS, CLAP, or HOLOS voice played as a drum;
- processors and modulators. LINK modulator reads another row's signal, and row plates show a cable between rows that listen to each other.

There are 29 recipes (PISTON, GABBER, FORGE, SWARF, ANVIL, WHITEOUT, TURBINE, ACID BATH and others).

On row page, **Shift + left / right** move along rack, **Shift + up / down** go to its other row, **up / down** choose knob and **left / right** turn it (Shift: five times as far). **Enter** swaps module for another of its kind. A row never listens to itself: FOLLOW or LINK pointed at its own row skips to the next.

## BDSM

Each row is a metallic percussion synthesizer: saw or square oscillator with pitch envelope, noise crossfade, driven LP / HP filter that can sing on its own, RUST / CORROSION distortion, and VOLUME stage with asymmetric clipping. Every envelope is decay-only. Menu effect (2ND OSC, PHASER, FLANGER, CHORUS) and MOD ASSIGN complete the voice.

There are no steps to write; rhythms are found by setting sequencer's ranges.

- **TEMPO** divides session's clock, /8 to X8. At X8 long DECAY turns into a drone.
- **RANDOM SKIPS** skips steps.
- **RANDOM STEP MOD** sends a random value each step to PITCH, NOISE or CUTOFF.
- **STEPS** locks them into a loop of 2 to 32 steps, or lets them run free.

Two patch cables per row patch the voice into itself (CLOCK > TRIG, CLOCK > INPUT, dead cable and others). There are 51 recipes (IRON LUNG, RUSTED HEART, WALL OF HISS, ACID BILE and others).

The row page shows panel in six sections: OSCILLATOR, FILTER, VOLUME and EFFECT above, SEQUENCER and PATCH below. **Shift + left / right** choose section, **Shift + up / down** the other row of sections, **up / down** a control and **left / right** turn it. **Enter** is TRIGGER button: it strikes the row, whether it is playing or not.

<img src="assets/screens/drumatic-bdsm.png" width="1024" height="768" alt="BDSM row: oscillator, filter, volume, effect, sequencer and patch" loading="lazy">

## GLEETCH

Each row is an FM percussion synthesizer: two sines in FM with feedback, resonant LP / HP / BP / NOTCH filter, amp envelope and pitch envelope (with LOOP), DRIVE and LEVEL. Sixteen knobs have a RANDOM range under them, which moves the knob to a new value on every hit. TRIG (share of hits that play), RAND (random velocity), VELO (velocity tracking) and MONO / POLY complete it.

Its sequencer is Euclidean: STEPS, PULSES, ROTATE, ACCENTS and CLOCK, with GLITCH layer of ratchet ROLLS at a RATE, GHOST notes, pitch JUMPs and MUTATE. Every random choice belongs to its place in the loop, so the loop repeats as it is unless MUTATE lets it change. There are 48 recipes, six per role.

The row page shows panel in seven sections: OSC, FILTER, AMP ENV and PITCH ENV above, OUT, RHYTHM and GLITCH below. The cross works as in BDSM. **FUNC + left / right** set selected knob's RANDOM range (a knob without one says NO RANGE). **Enter** strikes the row.

<img src="assets/screens/drumatic-gleetch.png" width="1024" height="768" alt="GLEETCH row: oscillator, filter, envelopes, euclidean rhythm and glitches" loading="lazy">

## NEURAL

Each row is a whole network: seven neurons, each with a voice of its own, so one row plays a whole pattern.

- **Network.** Neuron 1 hears the clock, one pulse per step of row's CLOCK. Each neuron counts pulses it hears. When count goes past its THRESHOLD (0 to 16) it fires: it strikes its voice, sends a pulse to every neuron listening to it, and starts counting again. OFFSET is where the count starts after reset. The network has no loops, so a connection that would make one is refused with NO LOOPS.
- **Per neuron:** LIKELIHOOD (whether its voice sounds; pulse goes on regardless), VELOCITY and VEL RAND, and RATCHET with its own chance, SIZE and REPEATS. Every chance belongs to its place in the bar, so a pattern repeats until the network or a threshold changes.
- **Per voice:** sine or rounded triangle carrier with FM under its own envelope, BEND envelope on pitch, TIMBRE (fold and crush), KLIK, metallic 606 / 808-style noise mixed with white noise, and LP / BP / HP filter. Voices can modulate each other through their FM and AM inputs and outputs. Each has LEVEL, PAN, DELAY send, MUTE and SOLO.

There are 14 recipes, each a kit of seven voices on a network of its own style (BASIC NET, HOUSE SYNAPSE, POLYRHYTHM MILL, CASCADE, ACID NEURON and others).

The row page draws the network on the left: neuron 1 in the middle, 2 to 7 round it, connections, each neuron's count against its threshold, and flash as it fires. On the right are the selected neuron's sections: NET, TRIG, OSC, ENV, KLIK, VCF and MIX. The row plate shows the network firing in miniature.

| To | Do this |
| --- | --- |
| Choose section | Shift + left / right |
| Choose neuron (and its voice) | Shift + up / down |
| On NET: choose target neuron | Up / down |
| On NET: make target listen to selected neuron, or stop | Right / left, or Enter |
| Elsewhere: choose control, turn it | Up / down, left / right |
| Elsewhere: strike neuron's voice | Enter |

Hold X draws new network and thresholds and keeps voices; neuron 1 always takes another rate, so the whole network counts afresh. FUNC + hold X moves voices and keeps network. Shift + hold B draws section shown for selected neuron (on NET, new network).

<img src="assets/screens/drumatic-neural.png" width="1024" height="768" alt="NEURAL row: seven neurons and their connections on the left, NET section on the right" loading="lazy">

## BYTEME

Each row is pure synthesis with no samples. A **CODE** of eight hex digits makes twelve sounds, one on each pad, by FRACTAL, SPECTRUM or FM synthesis (ALGORITHM; RANDOM picks one for each pad). The pads play into a reverb and an echo that every BYTEME row shares. A new code's sounds are made in the background: the row keeps playing its previous sounds until they are ready, then fades into them.

**BITSTREAM**, BYTEME's sequencer, chops breaks.

- **Break.** GROOVE gives kicks and snares (BREAK, JUNGLE, 2-STEP, HALFTIME, FOOTWORK, DEMBOW, BROKEN, DRILL, ELECTRO, SKIP, LIMP, SEVENS, CLAVE, SHUFFLE, STOMP, SCATTER), with hats, ghost notes and pickups. DENSITY sets how much of it plays; even at 100 % gaps between hits vary.
- **Edits.** The loop is cut into slices. CUT moves them and plays some backwards; SPLIT replays them at ×2, ×1.5, ×3 or ×½, for 32nds and triplet feels.
- **Phrase.** Each pass re-edits some slices (EVOLVE), the phrase ends in a fill, and LOOP (1 to 32 passes) starts it over. Rolls come only with RATCHETS on.
- **STATES.** Each hit recalls one of eight STATES of the sound, which set PAD, PITCH, LEVEL, ENVELOPE, GATE, PAN, REVERB and ECHO. SOURCE says which STATE a hit takes: ROLE (default: kicks take low STATES, snares middle, hats high), STEPS, BITS, CHAIN or GRAY. WANDER moves STATE now and then. A step can LOCK its own STATE, and with GLIDE it glides into it instead of jumping.

The row page has five sections:

- **CODE:** code and twelve pads as waveforms, each lit as it plays.
- **SOUND:** ALGORITHM, VOLUME, TRANSPOSE, STEREO.
- **BITS:** GENERATOR, GROOVE, SPLIT, CUT, EVOLVE, LOOP.
- **STATES:** eight STATES as coloured glyphs.
- **STEPS:** SOURCE, WANDER, and loop as the pass plays it, each step in colour of its STATE.

**Shift + left / right** choose section, **Shift + up / down** the pad (from any section), **up / down** a control and **left / right** turn it. On CODE, right makes a new code and left goes back through codes played; a LOCKed pad keeps its sound when the code changes. **Enter** strikes selected pad.

There are 16 recipes, two per role (BIT KICK, FM THUMP, FRACTAL SNAP, CHAIN BASS and others). Hold X draws new rhythm and keeps sounds and STATES. FUNC + hold X moves STATES and sound and keeps rhythm. Shift + hold B draws section shown (on CODE, new code).

<img src="assets/screens/drumatic-byteme.png" width="1024" height="768" alt="BYTEME row: CODE with twelve pads as waveforms, SOUND, BITS, STATES and STEPS" loading="lazy">

## MEKANOS

Each row is a kit and sequencer in one. Up to six sounds play on a macro oscillator (47 models, from CSAW to DATA), and each step plays one of them. The sequencer works by rules rather than dice: every decision comes from a chaos seeded by the pattern, so a pattern plays the same each time the transport starts, and snapshots and undo keep it.

### Kit

- **Sounds.** Each sound has its own MODEL, NOTE, FINE, TIMBRE, COLOR and LEVEL, and its own envelope: ATTACK (up to 2 s), DECAY, PITCH DECAY, PITCH TIME, BITS and RATE. **SOUND** on VOICE section chooses which one VOICE and ENVELOPE knobs turn.
- **Steps.** Each step plays one sound of the kit, with its own locks of MODEL, NOTE, DECAY, PITCH DECAY, TIMBRE and COLOR. A step's decay, TIMBRE and COLOR are drawn together, so a shorter hit is a brighter one.
- **Two voices.** A hit takes the quieter of the two, so a long sound (drone, pad, bowl) rings on under the hits after it.
- **LFO A and LFO B** move TIMBRE and COLOR at a division of tempo. They are read when a hit starts.

### Sequencer

- **Pointer** moves on by one step at a time. By CHAIN's odds it jumps instead to one of the step's permitted EXITS, so the loop is walked as a network rather than a line.
- **HITS and RANK.** Each step has a rank, and lowest ranks play. This means DENSITY thins a pattern from the top and keeps its strongest hits.
- **CLOCK** is a ratio of tempo: 1/2X, 2/3X, 3/4X, 1X, 5/4X, 4/3X, 3/2X or 2X. Rows at different ratios, and odd lengths such as 13 steps, slide against each other and meet again.
- **MUTATE** may move a hit, add or take an exit, or change a step's model at each turn of the loop. Now and then the loop goes home again, so changes come and go round a fixed pattern.
- **RULE** counts another row's hits (or its own), and at COUNT (2 to 16) does one thing: SWAP model, MUTE a loop, RESTART, REVERSE pointer, play a loop of SHORT hits, an OCTAVE up, or ROLL the next hit.
- **ROLLS** come 16 to 48 hits a second. CURVE makes them speed up like a ball coming to rest, or slow down, and each hit steps in pitch by ROLL PITCH. No roll plays with RATCHETS off.
- **CROSS.** Two lanes each take the contour of a row into PITCH, TIMBRE, COLOR, DECAY, MODEL, ADDRESS (pointer), LEVEL or CRUSH, either way. Cables over the rows show who listens to whom.
- **YIELD** leaves out a hit that lands within YIELD (up to 60 ms) of another row's hit, so hits seldom land together.

The row page shows panel in seven sections: VOICE, ENVELOPE, LFO and CROSS above, RHYTHM, ROLLS and LOGIC below. RHYTHM draws the loop as a ring of lamps round STEPS knob, each lamp in its sound's colour, accents and rolls big and pointer white. LOGIC lights a lamp for each hit the RULE has counted.

| To | Do this |
| --- | --- |
| Choose section | Shift + left / right |
| Other row of sections | Shift + up / down |
| Choose control, turn it | Up / down, left / right |
| Write value into step playing (MODEL, NOTE, TIMBRE, COLOR, DECAY, PITCH DECAY) | FUNC + left / right |
| Clear that control's locks from every step | FUNC + Enter |
| Strike the sound SOUND shows | Enter |

Hold X draws new rhythm and keeps sounds. FUNC + hold X moves tone and keeps rhythm. Shift + hold B draws section shown; on VOICE or ENVELOPE it draws every sound of the kit anew in its kind.

### ENGINE tab

On a MEKANOS row, ROW SETTINGS has an ENGINE tab between SOUND and RHYTHM. It holds what belongs to the engine rather than to the row.

- **VOICES:** OFF, each step plays its own sound; KIT, by CHANCE a step plays another sound of the kit; ALL, by CHANCE another sound on any of the 47 models. The choice comes from pattern's chaos, so it repeats as the pattern does. CHANCE is dim with VOICES OFF.
- **BENT:** distortion on the row. Circuit-bent filter (MODE A or B, BEND and RESONANCE) is followed by a second filter (CUTOFF: LP, HP, BP, NOTCH or PEAK) and moved by two LFOs synced to tempo. BENT is OFF or one of 24 presets (LOW WOBBLE, CORRODED, WUB, KICK MUNCH, STEP BENDER, RUPTURE and others). Choosing a preset sets all its values; MODE, BEND, RESONANCE, CUTOFF and MIX then turn them. Its knobs are dim with BENT OFF.

This gives two ways of working: one row as a whole kit, its sounds moving between steps, or a row per sound, layered, with VOICES OFF.

### Recipes

There are 64 recipes, eight per role (CRANKCASE, ESCAPEMENT, SPROCKET, CAMSHAFT, SPARK GAP, LINKAGE, FURNACE, SOLENOID and others). A recipe steers a draw but holds no pattern. It sets a kit of four to six kinds of sound out of twenty (KICK and SUB to DRONE, PAD, VOX and SWEEP), bones of the rhythm (ANCHOR, EUCLID, BOUNCE or SCATTER), and odds of rolls, chains, MUTATE, CROSS, RULE, BENT and VOICES.

Sounds go to steps by the order steps play in. Strongest steps on the beat take anchors (KICK, SUB, BASS), the next accents, the rest fills, and one or two steps sure to play take a long sound that rings under the rest.

## MORPHINE

Each row is one wavetable drum voice. It scans one or two wavetables while it sounds, adds noise and a click at the start of a hit, then goes through filter, amplifier and distortion. Its waves are read from a file you supply; see [File it needs](#file-it-needs).

- **STRUCTURE** decides what kind of drum a row is, and which other parts it has. There are 22: KICK, KICK FM, KICK METAL, SNARE, SNARE FM, SNARE TONE, HAT, HAT METAL, HAT CLASSIC, OPEN, OPEN METAL, CYMBAL, CYMBAL CLASSIC, RIDE, RIM, CLAP, SYNTH, BASS, TOM, PERC, COWBELL and ACCENT.
- **SYNTH and BASS** play in the session's key, and hold each note for as long as GATE says.
- **How hard a hit is** can move two values of the sound, so accents change colour as well as level.

### Panel

The row page shows ten parts as pictures, in two lines of five, with the chosen part's controls large beneath. A part the structure lacks is dark, and passed over.

| Part | What it holds |
| --- | --- |
| WAVE 1, WAVE 2 | One of 64 wavetables each, and how it is scanned: START, END, SPEED, CURVE, and sixteen ways through it |
| BODY | STRUCTURE, NOTE, and what that structure alone has, such as SWEEP for a kick or CLAPS for a clap |
| NOISE, TICK | Five noises and ten clicks, each with LEVEL and TIME |
| AMP | VOLUME, ATTACK, DECAY, BREAK (level where RELEASE takes over), RELEASE, SHAPE, DISTORTION |
| FILTER | Low, high or band pass, low or high shelf, or peak: CUTOFF, RESONANCE, GAIN |
| FILTER ENV | Envelope of the filter: DEPTH, ATTACK, DECAY, DELAY, INVERT, LOOP |
| VELOCITY | Two values moved by how hard a hit is, each from a threshold up |
| ENVELOPE | One more envelope, on any value |
| RHYTHM | STEPS, HITS, ROTATE, CLOCK (1/2X to 2X), GATE |

| To | Do this |
| --- | --- |
| Choose part | Shift + left / right |
| Part above or below | Shift + up / down |
| Choose control, turn it | Up / down, left / right |
| Strike row | Enter |

Hold X draws new rhythm and keeps sound. FUNC + hold X moves sound and keeps rhythm. Shift + hold X draws a whole new row from any MORPHINE recipe. Shift + hold B draws part shown.

On LFO page a MORPHINE row's macros are WAVE, WAVE SPEED, NOTE, DECAY, SWEEP, NOISE, TICK, CUTOFF and DISTORTION.

<img src="assets/screens/drumatic-morphine.png" width="1024" height="768" alt="MORPHINE row: ten parts as pictures, chosen part's controls large beneath" loading="lazy">

### MORPHINE recipes

There are 72 recipes, nine per role (BLACKOUT, TOURNIQUET, EYELASH, BELL JAR, APPLAUSE, KNUCKLES, LETHE, HEARTBEAT and others). A recipe names a structure, its waves, and ranges for what matters to it. Each draw plays one hit to itself and sets VOLUME from it, so recipes of one role are equally loud.

### File it needs

MORPHINE reads its waves from one file, `SystemCore.bin` (67116544 bytes), in `AMALTHEA/MORPHINE/` on the SD card. It isn't part of Amalthea. Sonicware offers it free on its own site, in the SD card folder of its CyDrums.

1. Open [Sonicware's downloads page](https://sonicware.jp/pages/downloads), or download [CyDrums_folder.zip](https://www.sonicware.co.jp/DL/CyDrums/CyDrums_folder.zip) directly.
2. Unzip it.
3. Copy `CyDrums/System/SystemCore.bin` to `AMALTHEA/MORPHINE/` on the SD card. Create the folder if it isn't there.

The waves are read when a row first plays MORPHINE, and take 64 MB of memory while in use, however many rows play them. Until they are read the panel says READING WAVES. Without the file a MORPHINE row is silent and its panel says NEEDS ITS WAVES. All other engines work as usual.

[TRACKER](tracker.html) plays MORPHINE too, from the same file.

## THRIFTY

Each row is a kit of five voices: KICK, HAT, SNARE, BLIP and BASS, each with a loop of its own. All five drink from one supply. A heavy kick leaves less for the hat after it, which thins out or doesn't speak at all. A gap lets the supply
fill again, and the next hit is whole. In other words, rhythm shapes the sound of the kit. It is a rule and not chance, so a loop sounds the same each time round once the supply has settled.

<img src="assets/screens/drumatic-thrifty.png" width="1024" height="768" alt="THRIFTY row: supply as a tank that empties and fills, five voices with curve, volts and loop, chosen voice's controls large beneath" loading="lazy">

The supply is drawn as a tank, with a mark at its lowest of late. Beside it each voice shows the curve of its step, the volts it gets and its loop.

| Part | Controls |
| --- | --- |
| SUPPLY | THRIFT (how slowly it fills: up to a second at the top), TANK (how much it holds), SPREAD (how far steps of a loop differ), CLOCK, VOLUME |
| Every voice | ON, TUNE, LEVEL, and THIRST: how much it takes. A voice at LEVEL 0 isn't heard and still drinks |
| Its colour | BODY for KICK, METAL for HAT, RATTLE for SNARE, FLUTTER for BLIP, BITE for BASS |
| Its step | GATE (how long), TILT (falling, flat or rising), POKE (how many volts it asks for), MELT (curve breaks up), CHOP (switched on and off, from a buzz to repeats) |
| Its loop | STEPS, HITS, ROTATE, TIME (how late in the step), CHANCE |

| To | Do this |
| --- | --- |
| Supply or voice | Shift + left / right |
| Line of controls above or below | Shift + up / down |
| Choose control, turn it | Up / down, left / right |
| Strike voice | Enter |

Hold X draws new rhythm and keeps sounds. FUNC + hold X moves sounds and supply and keeps rhythm. Shift + hold X draws a whole new row from any THRIFTY recipe. Shift + hold B draws the supply, or the voice chosen.

On LFO page a THRIFTY row's macros are THRIFT, TANK, TUNE, GATE, POKE, TILT, MELT, COLOUR and THIRST.

There are 45 recipes. The fourteen under KICK are whole kits (POOR HOUSE, LAST COIN, COLD RADIATOR, DRIPPING TAP and others), and the rest leave room for rows beside them. It needs no file. [GRANOLA](granola.html#thrifty) has it as a SOURCE.

## ROW SETTINGS (B)

**B** opens ROW SETTINGS for selected row; B again returns. There are three tabs, and four on a MEKANOS row. **Shift + F1 / F2** move between them, while F1 / F2 alone still choose the row. Up / down choose a row of the tab, left / right change it.

- **SOUND:** ENGINE, RECIPE, TUNE (−24 to +24 semitones), FILTER, CUTOFF, RESONANCE. Left / right on RECIPE give a row of the next or previous recipe; Enter draws the same recipe again.
- **ENGINE:** only on a MEKANOS row; see [ENGINE tab](#engine-tab).
- **RHYTHM:** TRACKER's timing. CLOCK (1/8 to 4X session tempo), DIRECTION (TRACKER's 19 ways through a pattern; FORWARD to begin with), LENGTH (3 to 32 steps), SHIFT (rotates pattern) and SWING (SESSION, or row's own). LENGTH and SHIFT apply to PATTERN; FOLLOW row shows the row it answers instead. Then three FEEL rows, below.
- **MIX:** LEVEL, PAN, WIDTH, DELAY and REVERB sends, and OUT. Each row's DELAY and REVERB sends start at 0, and a new draw keeps what you set. A HOLOS row seldom has a delay of its own, so DELAY send is the place to add one. OUT is described under [Speakers](#speakers).

Some engines rename RHYTHM rows for their own sequencer:

- In BDSM, CLOCK, LENGTH and SHIFT become TEMPO, STEPS and SKIPS.
- In GLEETCH, BYTEME, MEKANOS, MORPHINE and THRIFTY, LENGTH and SHIFT become STEPS and ROTATE. On a THRIFTY row they move all five loops at once. CLOCK of a MEKANOS, MORPHINE or THRIFTY row is a ratio, 1/2X to 2X.
- NEURAL row has CLOCK, RESET (NEVER, or every 1, 2, 4 or 8 bars), THRESHOLDS (every threshold except neuron 1's moved one up or one down, for a sparser or denser pattern), SHIFT (pattern moved along) and SWING.

<img src="assets/screens/drumatic-rhythm.png" width="1024" height="768" alt="ROW SETTINGS, RHYTHM: CLOCK, DIRECTION, LENGTH, SHIFT, SWING" loading="lazy">

### FEEL

RHYTHM tab ends with three rows, in every engine. Every new rhythm (hold X, new row, variation, Shift + hold B on a rhythm section) is drawn within them, and changing them changes the rhythm that is playing.

- **DENSITY** (40 % to begin with): how much of the pattern plays. It adds steps one by one, strongest first, and its first half is slow. At 40 % a kick takes about 4 steps of 16, a snare 2, hats 8 and a texture 1. At 60 % nearly half the steps play, at 80 % seven in ten, at 100 % all. In BDSM it sets the SKIPS, in GLEETCH the PULSES, in NEURAL the thresholds and likelihoods, in MEKANOS and MORPHINE the HITS. A BYTEME row plays a whole break, so at 40 % it keeps its kicks and snares and about half its hats.
- **COMPLEXITY** (0 % to begin with): how often a bar departs from the pattern. It stops and starts again, skips ahead, loops its last steps, rushes or drags, drops a step, or the fourth bar gets a fill. At 0 % the rhythm plays strictly, at 20 % about one bar in twenty departs from it, at 50 % one in five. What it drops or adds is learnt from the row: hits that always come are rarely lost, and changes fall where the pattern goes both ways. COMPLEXITY is also how often a new rhythm is a loose one instead of a structured one: never at 0 %, half of them at 45 %, always from about 70 %.
- **RATCHETS:** OFF to begin with. Enter switches them on, and left / right set their share. OFF means no hit ever repeats, fills included, whatever the engine's own knobs say. BDSM gains repeats of its own when they are on. In MEKANOS they are the odds that a step's roll plays.

A clock faster than sixteenths doesn't make a row busier until DENSITY is high, and rolls and clusters are drawn only with DENSITY at 60 % or more.

Sessions saved before build 274 keep their rhythms. Their DENSITY and COMPLEXITY open moved to where they play as they did.

<img src="assets/screens/drumatic-feel.png" width="1024" height="768" alt="ROW SETTINGS, RHYTHM: CLOCK, DIRECTION, LENGTH, SHIFT, SWING, then DENSITY, COMPLEXITY and RATCHETS" loading="lazy">

## New rhythms

A new rhythm is structured, in every engine and at any length or clock. The loop is cut into beats, and each kind of drum has a figure of its own: kick stands on strong places, snare answers between them, hats keep an even stream, textures take long gaps, and everything else plays a short motif. The same places come back through the loop, and its end may turn round. Which places they are is drawn anew each time.

Hold X changes rhythm and nothing else, in every engine: a HOLOS row keeps its note and gate, and a MEKANOS row its steps' own tones. At least half of the row's hits move each time. The old rhythm shifted by a step or two, or played at another clock, doesn't count as new. Shift + hold X draws a new sound along with its rhythm.

How hard hits are rises and falls smoothly over a few steps. First beat of a bar never gives way, and an accent hardly does. Sessions saved before build 276 play every hit as hard as they did.

## Keeping time

All rows run on one clock. Lengths and row CLOCK make polymeters and polyrhythms, but nothing runs free. Sequencers step on the transport, row LFOs and racks' modulators cycle on divisions of tempo, locked to the bar, and a row started late is in step with the others. A drawn pattern's length fits the bar (8, 16, 32 and the like; 3, 6, 12 or 24 on a triplet division), though one draw in eight is any length.

## Stopping

Play (or Shift + Play) stops the sequencer, never the sound. The voice's release and every tail ring out: rack's echoes, springs and rooms, and master DELAY and REVERB. A row falls quiet once it is silent; a tail that never dies away is cut after 20 s.

## LFO page (A)

**A** opens selected row's LFO page; A again returns. Each row has its own four LFOs and its own matrix, on two tabs chosen with **F1 / F2**.

- **LFOS:** each LFO has SHAPE, RATE and PHASE. RATE is a division of tempo: 4 BARS, 2 BARS, 1 BAR, 3/4, 1/2, 3/8, 1/4, 3/16, 1/4 T, 1/8, 1/8 T or 1/16.
- **MATRIX:** destinations down the side, four LFOs across. Move to a cell and press Enter; left / right then set amount, −100 to +100 in steps of 5 (Shift: 25). Enter again ends the edit. The first nine destinations are the engine's macros.

**Hold X** draws only the tab shown: new LFOs, or new matrix. **The die**, top right (up from the first row, then Enter), draws both.

## PERFORMANCE (FUNC + B)

**FUNC + B** turns PERFORMANCE on and off. PERF badge, top right, lights a disc for each button held. While it is on, X, A, Y and B are played like pads: each acts while held and stops the moment it is let go. Nothing they do is kept, and leaving DRUMATIC ends PERFORMANCE. All four can be held together or in turn, and each press draws anew. Shift + A still arms recorder.

| Hold | Does |
| --- | --- |
| X: SHUFFLE | Rows trade their steps in pieces of half a beat, a beat or half a bar: each row plays another row's steps on its own sound (kick keeps bar's first piece). Now and then a piece breaks (STUTTER, REPEAT, HALF or DOUBLE time), or a row twists: jump in pitch, filter, throw into DELAY or REVERB, accent, gap at the end of the bar |
| A: WOBBLE | Three to eight rows take one to three LFOs of their own on tempo divisions (pan, width, cutoff, resonance, pitch, level, sends, engine's macros). They fade in, and fade out when A is let go |
| Y: GATE | Playing rows are muted and opened in rhythm, in slices of a step, half a beat or a beat, shared by every row and never across a beat. In every slice at least one row plays and one is muted, and kick plays bar's first slice. What already rings rings on through a mute. Gating repeats every bar |
| B: FREEZE | Last beat, half beat or step is caught and played over and over, in time, in place of rows. Sequencers run on underneath, so letting go lands back on the beat |

Row plates show what is happening: number of the row whose steps a row is playing, hazard frame for a twist, wave for a wobble, slats across a shut row, and ice round plates during a freeze. The foot of the screen names what is held.

<img src="assets/screens/drumatic-perf.png" width="1024" height="768" alt="PERFORMANCE: PERF badge, rows shut by gate, borrowed steps and waves on plates" loading="lazy">

## Mixer (FUNC + Bank)

**FUNC + Bank** opens mixer: LEVEL, MUTE and SOLO for each row shown. Left / right choose the row, up / down the control. **Enter** begins and ends an edit: on LEVEL up / down move fader (Shift: ten times further), on MUTE or SOLO any direction switches it. FUNC + Bank again, Back, A or B return to the row.

## Snapshots (Bank)

**Bank** opens SNAPSHOTS, 64 slots in eight rows of eight. Cross chooses a slot; tap Bank to recall it, hold Bank to store into it. Sessions saved with 32 snapshots open with them in the first 32 slots.

A snapshot holds the whole machine: every row (its ENGINE, its patches of all eight engines, its loop, its LFOs and matrix, its OUT) with whether it plays, its mute and solo; rows shown; clock; key; effects; and LIFEBLOOD's network and whether it is bypassed. Whatever a HOLOS rack's SEQ has made up while playing is given back on recall. Recalling a snapshot starts and stops rows as they were, and rows still playing keep their place on the clock.

## Sessions (Shift + Bank)

**Shift + Bank** opens SESSIONS, 64 slots. Tap Bank to load selected slot, hold Bank to save into it. Loading a session never starts or stops a row. Leaving DRUMATIC offers to save the session, and coming back starts blank.

Up from top row of slots reaches **+**. Enter on it gives a new, blank session, as after a restart: one row, nothing playing, LIFEBLOOD blank, new random tempo and key. No saved session is touched.

### Session settings

**Enter** on SNAPSHOTS or SESSIONS page opens SESSION SETTINGS on TEMPO tab. F1 / F2 move between tabs, up / down choose row, left / right change it (Shift: ten times further). Enter, B or Back return to the row.

- **TEMPO:** TEMPO (10 to 300 BPM), SWING, ROOT and SCALE.
- **DELAY:** TIME, FEEDBACK, TONE and LEVEL. TONE colours echoes, DARK to the left of FLAT and BRIGHT to the right, and works inside the feedback loop, so each repeat is coloured a little more.
- **REVERB:** DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL.
- **COMP:** COMPRESSOR (ON or OFF, OFF in a new session), PROFILE, THRESHOLD, RATIO, ATTACK, RELEASE and MAKEUP (up to 18 dB after it). See [Compressor](#compressor).
- **SPEAKERS:** every output there is and the channel it plays; see [Speakers](#speakers).

### Compressor

One compressor works on the whole mix, before DELAY and REVERB come back. Off, the mix goes through untouched.

**PROFILE** sets its five knobs at once. Turn any of them by hand and it reads CUSTOM. There are twelve:

| PROFILE | What it does |
| --- | --- |
| GLUE | Holds mix together and lets peaks through |
| CLEAN | Catches loudest moments alone |
| PUNCH | Lets attack through and holds body |
| TIGHT | Quick and short |
| LEVEL | Slow: brings quiet and loud parts nearer to each other |
| LOUD | Dense, up against limiter |
| TECHNO, DUB, BREAKS, INDUSTRIAL, GABBER, ROOM | DRUMATIC's own |

GABBER is the heaviest of its own six, at 20:1 with 14 dB of MAKEUP. Snapshots and sessions hold every setting. Sessions saved before build 274 open with the compressor ON, at the values they had.

## Speakers

DRUMATIC can play on more than two channels: on the Brick's jack, an Elektron OUTBOX 8 and Bluetooth speakers at once. Two settings decide where a row is heard.

**SPEAKERS**, a tab of SESSION SETTINGS, lists every output there is: BRICK L and R, always; OUTBOX 8's eight outputs while one streams; and a left and right for each Bluetooth speaker playing, by its name. Up / down choose output, left / right set its channel, OFF or 1 to 16. Several outputs can play the same channel. An output nobody has set takes a default: BRICK plays 1 and 2, and the others take the next free channels from 3.

**ALIGN**, at bottom of the tab, deals with Bluetooth playing about 0.2 s late. On (50 to 500 ms, 200 to begin with), wired outputs wait that long, so everything plays together. Off, they play at once, and BRICK goes quiet when a Bluetooth speaker plays one of its channels, so the same sound is not heard twice.

**OUT**, on MIX tab of ROW SETTINGS, is where the row plays: a pair (1-2, 3-4 and so on to 15-16) or single channel (1 to 16). On a single channel the row plays left and right summed. Left / right offer only OUTs some output plays, and 1-2 always. A row whose channels no output plays falls back to 1-2, and its row shows PLAYS ON 1-2.

Each row is taken after its whole chain. Compressor acts on the mix and its gain is applied to every row on its way out, so each channel is compressed as its part of the mix is. There is still one DELAY and one REVERB for the whole machine. Their return is shared out among rows by how much each sends, and a row's tail stays on its channels after it stops sending. With LIFEBLOOD on, rows keep their OUTs: an effect plays on the OUT of a row that feeds it.

SPEAKERS settings are saved with the session. Snapshots and undo hold each row's OUT.

## LIFEBLOOD inside DRUMATIC

**Y** opens [LIFEBLOOD](lifeblood.html) with the rows as its inputs, and switches it on the first time. Its controls are LIFEBLOOD's own, Play included, which switches BYPASS. Bank opens its snapshots and Shift + Bank its settings. It has no sessions of its own: it is saved with the DRUMATIC session.

**Back** returns from LIFEBLOOD's inner pages to its field, then from field to rows. The network keeps playing until you leave DRUMATIC.

## Recording (Shift + A)

**Shift + A** arms [RECORDER](recorder.html) without leaving DRUMATIC. Red frame surrounds the screen, dim while armed and solid while a take runs, with ARMED, REC and the time, or TAIL at the bottom.

A take starts when a row starts playing and keeps the tail after the last one stops, until output stays below −90 dBFS for a second or RECORDER's TAIL limit is reached. Takes go into loaded RECORDER session, or into RECORDINGS when none is loaded. Each take records the mix as you hear it and, when the session is set to + STEMS, one stem per row. Shift + A again disarms recorder; leaving DRUMATIC disarms it too.

## Undo and redo

DRUMATIC remembers its last thirty changes. **FUNC + F1** undoes the last one and **FUNC + F2** redoes it; both keys light green while FUNC is held. F1 and F2 alone still choose the row or the tab. Hold **Shift**, then also **FUNC**, and F1 / F2 do the same, as in every appliance: on LIFEBLOOD's page that is the only way.

- Every random draw is a step, as is a value changed, row added, snapshot recalled, or LIFEBLOOD network grown.
- Storing a snapshot is a save, not a step, so undo never takes a stored snapshot away. A direction held on one value counts as one step.
- Popup names what came back, with UNDO or REDO large beneath it, or NOTHING TO UNDO.
- Play is never a step, and undo leaves what is playing as it is. The exception is a recalled snapshot: undoing it brings back everything, what was playing included.
- Entering DRUMATIC, loading a session or starting a blank one begins a new history. Saving and loading are not steps.

## DRUMATIC in PARLIAMENT

A DRUMATIC row can also sit in a seat of [PARLIAMENT](parliament.html), which hosts several appliances at once and plays them at one tempo and in one key. Its drummer seats can draw MEKANOS and THRIFTY too, and MORPHINE once its file is on the card. A seat keeps the house tempo rather than lifting it.
