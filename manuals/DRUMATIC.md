# DRUMATIC

DRUMATIC is an industrial drum machine of up to eight rows. Each row is a whole drum voice with its own sequencer, and the rows can follow and modulate each other. The rows sit side by side along the top of the screen as plates, and the selected row's panel fills the rest.

Each row plays one of six drum machines, its ENGINE: HOLOS, BDSM, GLEETCH, NEURAL, BYTEME or MEKANOS. Any mix is allowed, for instance four NEURAL rows beside two HOLOS and two GLEETCH rows. The rows, their mix, the LFOs, the transport, snapshots, sessions and LIFEBLOOD work the same way whatever the engine.

<img src="assets/screens/drumatic.png" width="1024" height="768" alt="DRUMATIC: eight drum rows as plates above one row's rack of modules and patch cables" loading="lazy">

## Opening and leaving

DRUMATIC is the first icon of the second home page: press down from the bottom row of the first page, then **Enter**.

It always opens blank and stopped, with one row. A blank session starts at a random tempo between 120 and 300 BPM, in a random root and scale. A row turned to MEKANOS lifts a tempo below 140 to a new one between 140 and 180. Nothing of a previous visit is kept, and nothing is saved unless you save it.

To leave, hold **FUNC** first, then also hold **Shift**. The reverse order is undo, described at the end. A prompt asks CANCEL / OK; OK then asks SAVE BEFORE EXIT?, NO / YES. YES saves into the loaded session slot (or the selected one) and returns home; NO discards the workspace.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In DRUMATIC |
| --- | --- | --- |
| D-pad | Cross | Choose a control; change its value |
| Start | Enter | Strike the row, or the engine's own action |
| Menu | Play | Start or stop the row |
| Select | Bank | Snapshots; with Shift, sessions; with FUNC, the mixer |
| L1 | Shift | Hold for sections, larger steps and other gestures |
| R1 | FUNC | Hold for variations and PERFORMANCE |
| L2 | Back | Return to the row |
| R2 | Home | Return to the row |
| F1 / F2 | F1 / F2 | Previous / next row |
| X, Y, A, B | X, Y, A, B | Random draws, LIFEBLOOD, the LFO page, ROW SETTINGS |

"Hold" means 0.8 s unless stated otherwise. A held button acts once, and letting it go does not act again.

## Rows

A blank session shows one row. The **+** at the far end of the top line adds the next row of the kit: F2 past the last row reaches it, and Enter adds the row and selects it. Rows can be added up to eight, after which the + is gone. A row on its own plays a pattern of its own rather than following a row that isn't there. Sessions saved before build 139 show all eight rows.

<img src="assets/screens/drumatic-rows-one.png" width="1024" height="768" alt="A blank DRUMATIC session: one row and the + to add the next" loading="lazy">

The recipes cover eight roles: KICK, SNARE, HATS, METAL, NOISE, PERC, TEXTURE and PULSE. The first kit draws one row of each role, in that order, so the rows you add arrive in that order too.

**ENGINE** is the first row of ROW SETTINGS, SOUND tab; left / right change it. Each row keeps a patch of each engine, so switching back and forth loses nothing. Switching to an engine the row has never played draws it a patch. Sessions saved before build 137, when one ENGINE served the whole session, keep that engine on every row.

A MEKANOS row has a fourth tab in ROW SETTINGS, ENGINE, between SOUND and RHYTHM.

<img src="assets/screens/drumatic-row-engine.png" width="1024" height="768" alt="ROW SETTINGS, SOUND: ENGINE set to BYTEME, then RECIPE, TUNE, FILTER, CUTOFF and RESONANCE" loading="lazy">

## Controls

| To | Do this |
| --- | --- |
| Previous / next row | F1 / F2 |
| Add a row (up to eight) | F2 past the last row, to the **+**, then Enter |
| Start / stop this row | Play |
| Start / stop all rows | Shift + Play |
| A new rhythm for the row (at least half its hits move) | Hold X |
| A new patch: a whole row from any recipe of its engine | Shift + hold X |
| A variation in the row's tone, the rhythm kept (the popup says VARIATION) | FUNC + hold X |
| The selected module or section drawn anew, the rest of the row kept (the popup says RANDOM) | Shift + hold B, on the row page |
| ROW SETTINGS | B |
| The LFO page | A |
| LIFEBLOOD over the rows | Y |
| PERFORMANCE on / off | FUNC + B |
| Arm / disarm the recorder | Shift + A |
| Snapshots / sessions / mixer | Bank / Shift + Bank / FUNC + Bank |

The three X gestures work on the row page and in ROW SETTINGS.

Shift + hold B keeps what makes the module itself. A HOLOS module keeps its kind (a SEQ keeps its tempo, a LINK the row it listens to). A BDSM, GLEETCH, NEURAL, BYTEME or MEKANOS section draws within ranges that always sound, and a rhythm section always gives another rhythm.

## HOLOS

HOLOS is the default engine. Each row is a whole HOLOS rack, as on a GRANOLA HOLOS track:

- a SEQ that plays the rhythm: a PATTERN, or FOLLOW, which answers another row's hits;
- a drum VOICE: KICK, SNARE, HATS, CLAP, or a HOLOS voice played as a drum;
- processors and modulators. A LINK modulator reads another row's signal, and the row plates show a cable between rows that listen to each other.

There are 29 recipes (PISTON, GABBER, FORGE, SWARF, ANVIL, WHITEOUT, TURBINE, ACID BATH and others).

On the row page, **Shift + left / right** move along the rack, **Shift + up / down** go to its other row, **up / down** choose a knob and **left / right** turn it (Shift: five times as far). **Enter** swaps the module for another of its kind. A row never listens to itself: a FOLLOW or LINK pointed at its own row skips to the next.

## BDSM

Each row is a percussion synthesizer after the Body Synths Metal Fetishist: a saw or square oscillator with a pitch envelope, a noise crossfade, a driven LP / HP filter that can sing on its own, RUST / CORROSION distortion, and a VOLUME stage with asymmetric clipping. Every envelope is decay-only. A menu effect (2ND OSC, PHASER, FLANGER, CHORUS) and MOD ASSIGN complete the voice.

There are no steps to write; rhythms are found by setting the sequencer's ranges.

- **TEMPO** divides the session's clock, /8 to X8. At X8 a long DECAY turns into a drone.
- **RANDOM SKIPS** skips steps.
- **RANDOM STEP MOD** sends a random value each step to PITCH, NOISE or CUTOFF.
- **STEPS** locks them into a loop of 2 to 32 steps, or lets them run free.

Two patch cables per row take the instrument's self-patches (CLOCK > TRIG, CLOCK > INPUT, a dead cable and others). There are 51 recipes (IRON LUNG, RUSTED HEART, WALL OF HISS, ACID BILE and others), many after the pages of its Preset Book.

The row page shows the panel in six sections: OSCILLATOR, FILTER, VOLUME and EFFECT above, SEQUENCER and PATCH below. **Shift + left / right** choose a section, **Shift + up / down** the other row of sections, **up / down** a control and **left / right** turn it. **Enter** is the TRIGGER button: it strikes the row, whether it is playing or not.

<img src="assets/screens/drumatic-bdsm.png" width="1024" height="768" alt="A BDSM row: oscillator, filter, volume, effect, sequencer and patch" loading="lazy">

## GLEETCH

Each row is one part of Inear Display's Ephemere, an FM percussion synthesizer: two sines in FM with feedback, a resonant LP / HP / BP / NOTCH filter, an amp envelope and a pitch envelope (with LOOP), DRIVE and LEVEL. Sixteen knobs have a RANDOM range under them, which moves the knob to a new value on every hit. TRIG (the share of hits that play), RAND (random velocity), VELO (velocity tracking) and MONO / POLY complete it.

Its sequencer is Euclidean: STEPS, PULSES, ROTATE, ACCENTS and CLOCK, with a GLITCH layer of ratchet ROLLS at a RATE, GHOST notes, pitch JUMPs and MUTATE. Every random choice belongs to its place in the loop, so the loop repeats as it is unless MUTATE lets it change. There are 48 recipes, six per role, including Bref's kick.

The row page shows the panel in seven sections: OSC, FILTER, AMP ENV and PITCH ENV above, OUT, RHYTHM and GLITCH below. The cross works as in BDSM. **FUNC + left / right** set the selected knob's RANDOM range (a knob without one says NO RANGE). **Enter** strikes the row.

<img src="assets/screens/drumatic-gleetch.png" width="1024" height="768" alt="A GLEETCH row: oscillator, filter, envelopes, a euclidean rhythm and glitches" loading="lazy">

## NEURAL

Each row is a whole network after Audio Damage's Axon 3: seven neurons, each with a voice of its own, so one row plays a whole pattern.

- **The network.** Neuron 1 hears the clock, one pulse per step of the row's CLOCK. Each neuron counts the pulses it hears. When the count goes past its THRESHOLD (0 to 16) it fires: it strikes its voice, sends a pulse to every neuron listening to it, and starts counting again. OFFSET is where the count starts after a reset. The network has no loops, so a connection that would make one is refused with NO LOOPS.
- **Per neuron:** LIKELIHOOD (whether its voice sounds; the pulse goes on regardless), VELOCITY and VEL RAND, and a RATCHET with its own chance, SIZE and REPEATS. Every chance belongs to its place in the bar, so a pattern repeats until the network or a threshold changes.
- **Per voice:** a sine or rounded triangle carrier with FM under its own envelope, a BEND envelope on the pitch, TIMBRE (fold and crush), a KLIK, a metallic 606 / 808-style noise mixed with white noise, and an LP / BP / HP filter. Voices can modulate each other through their FM and AM inputs and outputs. Each has LEVEL, PAN, a DELAY send, MUTE and SOLO.

There are 14 recipes, each a kit of seven voices on a network of its own style (BASIC NET, HOUSE SYNAPSE, POLYRHYTHM MILL, CASCADE, ACID NEURON and others).

The row page draws the network on the left: neuron 1 in the middle, 2 to 7 round it, the connections, each neuron's count against its threshold, and a flash as it fires. On the right are the selected neuron's sections: NET, TRIG, OSC, ENV, KLIK, VCF and MIX. The row plate shows the network firing in miniature.

| To | Do this |
| --- | --- |
| Choose a section | Shift + left / right |
| Choose a neuron (and its voice) | Shift + up / down |
| On NET: choose the target neuron | Up / down |
| On NET: make the target listen to the selected neuron, or stop | Right / left, or Enter |
| Elsewhere: choose a control, turn it | Up / down, left / right |
| Elsewhere: strike the neuron's voice | Enter |

Hold X draws a new network and thresholds and keeps the voices; neuron 1 always takes another rate, so the whole network counts afresh. FUNC + hold X moves the voices and keeps the network. Shift + hold B draws the section shown for the selected neuron (on NET, a new network).

<img src="assets/screens/drumatic-neural.png" width="1024" height="768" alt="A NEURAL row: seven neurons and their connections on the left, the NET section on the right" loading="lazy">

## BYTEME

Each row is NightRadio's Relic Waves, rebuilt from the app itself. It is pure synthesis with no samples. A **CODE** of eight hex digits makes twelve sounds, one on each pad, by FRACTAL, SPECTRUM or FM synthesis (the ALGORITHM; RANDOM picks one for each pad), through Relic's own stages. The pads play as Relic's sampler plays them, into a RELIC FX bus (Relic's reverb and echo) that every BYTEME row shares. A new code's sounds are made in the background: the row keeps playing its previous sounds until they are ready, then fades into them.

**BITSTREAM**, BYTEME's sequencer, chops breaks.

- **The break.** A GROOVE gives the kicks and snares (BREAK, JUNGLE, 2-STEP, HALFTIME, FOOTWORK, DEMBOW, BROKEN, DRILL, ELECTRO, SKIP, LIMP, SEVENS, CLAVE, SHUFFLE, STOMP, SCATTER), with hats, ghost notes and pickups. DENSITY sets how much of it plays; even at 100 % the gaps between hits vary.
- **The edits.** The loop is cut into slices. CUT moves them and plays some backwards; SPLIT replays them at ×2, ×1.5, ×3 or ×½, for 32nds and triplet feels.
- **The phrase.** Each pass re-edits some slices (EVOLVE), the phrase ends in a fill, and LOOP (1 to 32 passes) starts it over. Rolls come only with RATCHETS on.
- **STATES.** Each hit recalls one of eight STATES of the sound, which set PAD, PITCH, LEVEL, ENVELOPE, GATE, PAN, REVERB and ECHO. The SOURCE says which STATE a hit takes: ROLE (the default: kicks take the low STATES, snares the middle, hats the high), STEPS, BITS, CHAIN or GRAY. WANDER moves the STATE now and then. A step can LOCK its own STATE, and with GLIDE it glides into it instead of jumping.

The row page has five sections:

- **CODE:** the code and the twelve pads as waveforms, each lit as it plays.
- **SOUND:** ALGORITHM, VOLUME, TRANSPOSE, STEREO.
- **BITS:** GENERATOR, GROOVE, SPLIT, CUT, EVOLVE, LOOP.
- **STATES:** the eight STATES as coloured glyphs.
- **STEPS:** SOURCE, WANDER, and the loop as the pass plays it, each step in the colour of its STATE.

**Shift + left / right** choose a section, **Shift + up / down** the pad (from any section), **up / down** a control and **left / right** turn it. On CODE, right is Relic's NEXT and left goes back through the codes played; a LOCKed pad keeps its sound when the code changes. **Enter** strikes the selected pad.

There are 16 recipes, two per role (BIT KICK, FM THUMP, FRACTAL SNAP, CHAIN BASS and others). Hold X draws a new rhythm and keeps the sounds and STATES. FUNC + hold X moves the STATES and the sound and keeps the rhythm. Shift + hold B draws the section shown (on CODE, a new code).

<img src="assets/screens/drumatic-byteme.png" width="1024" height="768" alt="A BYTEME row: the CODE with twelve pads as waveforms, SOUND, BITS, STATES and STEPS" loading="lazy">

## MEKANOS

Each row is a kit and a sequencer in one, after the idea of the Spherical Sound Society's ONO-SENDAI. Up to six sounds play on the macro oscillator of Mutable Instruments' Braids (47 models, from CSAW to DATA), and each step plays one of them. The sequencer works by rules rather than dice, in the manner Autechre and Richard Devine have described: every decision comes from a chaos seeded by the pattern, so a pattern plays the same each time the transport starts, and snapshots and undo keep it.

### The kit

- **Sounds.** Each sound has its own MODEL, NOTE, FINE, TIMBRE, COLOR and LEVEL, and its own envelope: ATTACK (up to 2 s), DECAY, PITCH DECAY, PITCH TIME, BITS and RATE. **SOUND** on the VOICE section chooses which one the VOICE and ENVELOPE knobs turn.
- **Steps.** Each step plays one sound of the kit, with its own locks of MODEL, NOTE, DECAY, PITCH DECAY, TIMBRE and COLOR. A step's decay, TIMBRE and COLOR are drawn together, so a shorter hit is a brighter one.
- **Two voices.** A hit takes the quieter of the two, so a long sound (a drone, a pad, a bowl) rings on under the hits after it.
- **LFO A and LFO B** move TIMBRE and COLOR at a division of the tempo. They are read when a hit starts.

### The sequencer

- **The pointer** moves on by one step at a time. By CHAIN's odds it jumps instead to one of the step's permitted EXITS, so the loop is walked as a network rather than a line.
- **HITS and RANK.** Each step has a rank, and the lowest ranks play. This means DENSITY thins a pattern from the top and keeps its strongest hits.
- **CLOCK** is a ratio of the tempo: 1/2X, 2/3X, 3/4X, 1X, 5/4X, 4/3X, 3/2X or 2X. Rows at different ratios, and odd lengths such as 13 steps, slide against each other and meet again.
- **MUTATE** may move a hit, add or take an exit, or change a step's model at each turn of the loop. Now and then the loop goes home again, so the changes come and go round a fixed pattern.
- **The RULE** counts another row's hits (or its own), and at COUNT (2 to 16) does one thing: SWAP the model, MUTE a loop, RESTART, REVERSE the pointer, play a loop of SHORT hits, an OCTAVE up, or ROLL the next hit.
- **ROLLS** come 16 to 48 hits a second. CURVE makes them speed up like a ball coming to rest, or slow down, and each hit steps in pitch by ROLL PITCH. No roll plays with RATCHETS off.
- **CROSS.** Two lanes each take the contour of a row into PITCH, TIMBRE, COLOR, DECAY, MODEL, ADDRESS (the pointer), LEVEL or CRUSH, either way. The cables over the rows show who listens to whom.
- **YIELD** leaves out a hit that lands within YIELD (up to 60 ms) of another row's hit, so hits seldom land together.

The row page shows the panel in seven sections: VOICE, ENVELOPE, LFO and CROSS above, RHYTHM, ROLLS and LOGIC below. RHYTHM draws the loop as a ring of lamps round the STEPS knob, each lamp in its sound's colour, accents and rolls big and the pointer white. LOGIC lights a lamp for each hit the RULE has counted.

| To | Do this |
| --- | --- |
| Choose a section | Shift + left / right |
| The other row of sections | Shift + up / down |
| Choose a control, turn it | Up / down, left / right |
| Write a value into the step playing (MODEL, NOTE, TIMBRE, COLOR, DECAY, PITCH DECAY) | FUNC + left / right |
| Clear that control's locks from every step | FUNC + Enter |
| Strike the sound SOUND shows | Enter |

Hold X draws a new rhythm and keeps the sounds. FUNC + hold X moves the tone and keeps the rhythm. Shift + hold B draws the section shown; on VOICE or ENVELOPE it draws every sound of the kit anew in its kind.

### The ENGINE tab

On a MEKANOS row, ROW SETTINGS has an ENGINE tab between SOUND and RHYTHM. It holds what belongs to the engine rather than to the row.

- **VOICES:** OFF, each step plays its own sound; KIT, by CHANCE a step plays another sound of the kit; ALL, by CHANCE another sound on any of the 47 models. The choice comes from the pattern's chaos, so it repeats as the pattern does. CHANCE is dim with VOICES OFF.
- **BENT:** a distortion on the row, after Sinevibes' Malfunction. A circuit-bent filter (MODE A or B, BEND and RESONANCE) is followed by a second filter (CUTOFF: LP, HP, BP, NOTCH or PEAK) and moved by two LFOs synced to the tempo. BENT is OFF or one of 24 presets (LOW WOBBLE, CORRODED, WUB, KICK MUNCH, STEP BENDER, RUPTURE and others). Choosing a preset sets all its values; MODE, BEND, RESONANCE, CUTOFF and MIX then turn them. Its knobs are dim with BENT OFF.

This gives two ways of working: one row as a whole kit, its sounds moving between the steps, or a row per sound, layered, with VOICES OFF.

### Recipes

There are 64 recipes, eight per role (CRANKCASE, ESCAPEMENT, SPROCKET, CAMSHAFT, SPARK GAP, LINKAGE, FURNACE, SOLENOID and others). A recipe steers a draw but holds no pattern. It sets a kit of four to six kinds of sound out of twenty (KICK and SUB to DRONE, PAD, VOX and SWEEP), the bones of the rhythm (ANCHOR, EUCLID, BOUNCE or SCATTER), and the odds of rolls, chains, MUTATE, CROSS, the RULE, BENT and VOICES.

The sounds go to the steps by the order the steps play in. The strongest steps on the beat take the anchors (KICK, SUB, BASS), the next the accents, the rest the fills, and one or two steps sure to play take a long sound that rings under the rest.

## ROW SETTINGS (B)

**B** opens ROW SETTINGS for the selected row; B again returns. There are three tabs, and four on a MEKANOS row. **Shift + F1 / F2** move between them, while F1 / F2 alone still choose the row. Up / down choose a row of the tab, left / right change it.

- **SOUND:** ENGINE, RECIPE, TUNE (−24 to +24 semitones), FILTER, CUTOFF, RESONANCE. Left / right on RECIPE give a row of the next or previous recipe; Enter draws the same recipe again.
- **ENGINE:** only on a MEKANOS row; see [The ENGINE tab](#the-engine-tab).
- **RHYTHM:** the TRACKER's timing. CLOCK (1/8 to 4X the session tempo), DIRECTION (the TRACKER's 19 ways through a pattern; FORWARD to begin with), LENGTH (3 to 32 steps), SHIFT (rotates the pattern) and SWING (SESSION, or the row's own). LENGTH and SHIFT apply to a PATTERN; a FOLLOW row shows the row it answers instead. Then the three FEEL rows, below.
- **MIX:** LEVEL, PAN, WIDTH, the DELAY and REVERB sends, and OUT. Each row's DELAY and REVERB sends start at 0, and a new draw keeps what you set. A HOLOS row seldom has a delay of its own, so the DELAY send is the place to add one. OUT is described under [Speakers](#speakers).

Some engines rename the RHYTHM rows for their own sequencer:

- In BDSM, CLOCK, LENGTH and SHIFT become TEMPO, STEPS and SKIPS.
- In GLEETCH, BYTEME and MEKANOS, LENGTH and SHIFT become STEPS and ROTATE. A MEKANOS row's CLOCK is a ratio, 1/2X to 2X.
- A NEURAL row has CLOCK, RESET (NEVER, or every 1, 2, 4 or 8 bars), THRESHOLDS (every threshold except neuron 1's moved one up or one down, for a sparser or denser pattern), SHIFT (the pattern moved along) and SWING.

<img src="assets/screens/drumatic-rhythm.png" width="1024" height="768" alt="ROW SETTINGS, RHYTHM: CLOCK, DIRECTION, LENGTH, SHIFT, SWING" loading="lazy">

### The FEEL

The RHYTHM tab ends with three rows, in every engine. Every new rhythm (hold X, a new row, a variation, Shift + hold B on a rhythm section) is drawn within them, and changing them changes the rhythm that is playing.

- **DENSITY:** the share of the steps that play, 30 % to begin with (5 of 16). In BDSM it sets the SKIPS, in GLEETCH the PULSES, in NEURAL the thresholds and likelihoods, in MEKANOS the HITS. A MEKANOS loop plays more than one sound would: 30 % plays 44 % of its steps, because a kit shares the steps out.
- **COMPLEXITY** (20 % to begin with): how often a bar departs from the pattern. It stops and starts again, skips ahead, loops its last steps, rushes or drags, drops a step, or the fourth bar gets a fill. At 0 % the rhythm plays strictly. More COMPLEXITY never makes it much busier.
- **RATCHETS:** OFF to begin with. Enter switches them on, and left / right set their share. OFF means no hit ever repeats, fills included, whatever the engine's own knobs say. BDSM gains repeats of its own when they are on. In MEKANOS they are the odds that a step's roll plays.

Sessions saved before build 140 keep playing as they did.

<img src="assets/screens/drumatic-feel.png" width="1024" height="768" alt="ROW SETTINGS, RHYTHM: CLOCK, DIRECTION, LENGTH, SHIFT, SWING, then DENSITY, COMPLEXITY and RATCHETS" loading="lazy">

## Keeping time

All the rows run on one clock. Lengths and the row CLOCK make polymeters and polyrhythms, but nothing runs free. The sequencers step on the transport, the row LFOs and the racks' modulators cycle on divisions of the tempo, locked to the bar, and a row started late is in step with the others. A drawn pattern's length fits the bar (8, 16, 32 and the like; 3, 6, 12 or 24 on a triplet division), though one draw in eight is any length.

Hold X never repeats a rhythm: in every engine at least half of the row's hits move each time, because the row is drawn again until they do. Every draw places steps of its own and now and then takes a style from outside the recipe, so a loop that hits nearly every step can become much sparser.

## Stopping

Play (or Shift + Play) stops the sequencer, never the sound. The voice's release and every tail ring out: the rack's echoes, springs and rooms, and the master DELAY and REVERB. A row falls quiet once it is silent; a tail that never dies away is cut after 20 s.

## The LFO page (A)

**A** opens the selected row's LFO page; A again returns. Each row has its own four LFOs and its own matrix, on two tabs chosen with **F1 / F2**.

- **LFOS:** each LFO has SHAPE, RATE and PHASE. RATE is a division of the tempo: 4 BARS, 2 BARS, 1 BAR, 3/4, 1/2, 3/8, 1/4, 3/16, 1/4 T, 1/8, 1/8 T or 1/16.
- **MATRIX:** the destinations down the side, the four LFOs across. Move to a cell and press Enter; left / right then set the amount, −100 to +100 in steps of 5 (Shift: 25). Enter again ends the edit. The first nine destinations are the engine's macros.

**Hold X** draws only the tab shown: new LFOs, or a new matrix. **The die**, top right (up from the first row, then Enter), draws both.

## PERFORMANCE (FUNC + B)

**FUNC + B** turns PERFORMANCE on and off. A PERF badge, top right, lights a disc for each button held. While it is on, X, A, Y and B are played like pads: each acts while held and stops the moment it is let go. Nothing they do is kept, and leaving DRUMATIC ends PERFORMANCE. All four can be held together or in turn, and each press draws anew. Shift + A still arms the recorder.

| Hold | Does |
| --- | --- |
| X: SHUFFLE | The rows trade their steps in pieces of half a beat, a beat or half a bar: each row plays another row's steps on its own sound (a kick keeps the bar's first piece). Now and then a piece breaks (STUTTER, REPEAT, HALF or DOUBLE time), or a row twists: a jump in pitch, a filter, a throw into the DELAY or REVERB, an accent, a gap at the end of the bar |
| A: WOBBLE | Three to eight rows take one to three LFOs of their own on tempo divisions (pan, width, cutoff, resonance, pitch, level, the sends, the engine's macros). They fade in, and fade out when A is let go |
| Y: GATE | The playing rows are muted and opened in rhythm, in slices of a step, half a beat or a beat, shared by every row and never across a beat. In every slice at least one row plays and one is muted, and the kick plays the bar's first slice. What already rings rings on through a mute. The gating repeats every bar |
| B: FREEZE | The last beat, half beat or step is caught and played over and over, in time, in place of the rows. The sequencers run on underneath, so letting go lands back on the beat |

The row plates show what is happening: the number of the row whose steps a row is playing, a hazard frame for a twist, a wave for a wobble, slats across a shut row, and ice round the plates during a freeze. The foot of the screen names what is held.

<img src="assets/screens/drumatic-perf.png" width="1024" height="768" alt="PERFORMANCE: the PERF badge, rows shut by the gate, borrowed steps and waves on the plates" loading="lazy">

## Mixer (FUNC + Bank)

**FUNC + Bank** opens the mixer: LEVEL, MUTE and SOLO for each row shown. Left / right choose the row, up / down the control. **Enter** begins and ends an edit: on LEVEL up / down move the fader (Shift: ten times further), on MUTE or SOLO any direction switches it. FUNC + Bank again, Back, A or B return to the row.

## Snapshots (Bank)

**Bank** opens SNAPSHOTS, 64 slots in eight rows of eight. The cross chooses a slot; tap Bank to recall it, hold Bank to store into it. Sessions saved with 32 snapshots open with them in the first 32 slots.

A snapshot holds the whole machine: every row (its ENGINE, its patches of all six engines, its loop, its LFOs and matrix, its OUT) with whether it plays, its mute and solo; the rows shown; the clock; the key; the effects; and LIFEBLOOD's network and whether it is bypassed. Whatever a HOLOS rack's SEQ has made up while playing is given back on recall. Recalling a snapshot starts and stops the rows as they were, and rows still playing keep their place on the clock.

## Sessions (Shift + Bank)

**Shift + Bank** opens SESSIONS, 64 slots. Tap Bank to load the selected slot, hold Bank to save into it. Loading a session never starts or stops a row. Leaving DRUMATIC offers to save the session, and coming back starts blank.

Up from the top row of slots reaches the **+**. Enter on it gives a new, blank session, as after a restart: one row, nothing playing, LIFEBLOOD blank, a new random tempo and key. No saved session is touched.

### Session settings

**Enter** on the SNAPSHOTS or SESSIONS page opens SESSION SETTINGS on the TEMPO tab. F1 / F2 move between the tabs, up / down choose a row, left / right change it (Shift: ten times further). Enter, B or Back return to the row.

- **TEMPO:** TEMPO (10 to 300 BPM), SWING, ROOT and SCALE.
- **DELAY:** TIME, FEEDBACK, TONE and LEVEL. TONE colours the echoes, DARK to the left of FLAT and BRIGHT to the right, and works inside the feedback loop, so each repeat is coloured a little more.
- **REVERB:** DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL.
- **COMP:** THRESHOLD, RATIO, ATTACK and RELEASE, on the mix before the DELAY and REVERB returns.
- **SPEAKERS:** every output there is and the channel it plays; see [Speakers](#speakers).

## Speakers

DRUMATIC can play on more than two channels: on the Brick's jack, an Elektron OUTBOX 8 and Bluetooth speakers at once. Two settings decide where a row is heard.

**SPEAKERS**, a tab of SESSION SETTINGS, lists every output there is: BRICK L and R, always; the OUTBOX 8's eight outputs while one streams; and a left and right for each Bluetooth speaker playing, by its name. Up / down choose an output, left / right set its channel, OFF or 1 to 16. Several outputs can play the same channel. An output nobody has set takes a default: the BRICK plays 1 and 2, and the others take the next free channels from 3.

**ALIGN**, at the bottom of the tab, deals with Bluetooth playing about 0.2 s late. On (50 to 500 ms, 200 to begin with), the wired outputs wait that long, so everything plays together. Off, they play at once, and the BRICK goes quiet when a Bluetooth speaker plays one of its channels, so the same sound is not heard twice.

**OUT**, on the MIX tab of ROW SETTINGS, is where the row plays: a pair (1-2, 3-4 and so on to 15-16) or a single channel (1 to 16). On a single channel the row plays left and right summed. Left / right offer only the OUTs some output plays, and 1-2 always. A row whose channels no output plays falls back to 1-2, and its row shows PLAYS ON 1-2.

Each row is taken after its whole chain. The compressor acts on the mix and its gain is applied to every row on its way out, so each channel is compressed as its part of the mix is. There is still one DELAY and one REVERB for the whole machine. Their return is shared out among the rows by how much each sends, and a row's tail stays on its channels after it stops sending. LIFEBLOOD's mix plays on 1-2.

The SPEAKERS settings are saved with the session. Snapshots and undo hold each row's OUT.

## LIFEBLOOD inside DRUMATIC

**Y** opens [LIFEBLOOD](lifeblood.html) with the rows as its inputs, and switches it on the first time. Its controls are LIFEBLOOD's own, Play included, which switches BYPASS. Bank opens its snapshots and Shift + Bank its settings. It has no sessions of its own: it is saved with the DRUMATIC session.

**Back** returns from LIFEBLOOD's inner pages to its field, then from the field to the rows. The network keeps playing until you leave DRUMATIC.

## Recording (Shift + A)

**Shift + A** arms the [RECORDER](recorder.html) without leaving DRUMATIC. A red frame surrounds the screen, dim while armed and solid while a take runs, with ARMED, REC and the time, or TAIL at the bottom.

A take starts when a row starts playing and keeps the tail after the last one stops, until the output stays below −90 dBFS for a second or the RECORDER's TAIL limit is reached. Takes go into the loaded RECORDER session, or into RECORDINGS when none is loaded. Each take records the mix as you hear it and, when the session is set to + STEMS, one stem per row. Shift + A again disarms the recorder; leaving DRUMATIC disarms it too.

## Undo and redo

DRUMATIC remembers its last twenty changes. Hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1** undoes the last change and **F2** redoes it; keep both held to step further.

- Every random draw is a step, as is a value changed, a row added, a snapshot recalled, or a LIFEBLOOD network grown.
- Storing a snapshot is a save, not a step, so undo never takes a stored snapshot away. A direction held on one value counts as one step.
- A popup names what came back, with UNDO or REDO large beneath it, or NOTHING TO UNDO.
- Play is never a step, and undo leaves what is playing as it is. The exception is a recalled snapshot: undoing it brings back everything, what was playing included.
- Entering DRUMATIC, loading a session or starting a blank one begins a new history. Saving and loading are not steps.

## DRUMATIC in PARLIAMENT

A DRUMATIC row can also sit in a seat of [PARLIAMENT](parliament.html), which hosts several appliances at once and plays them at one tempo and in one key. Its drummer seats can draw MEKANOS too, and a seat keeps the house tempo rather than lifting it.
