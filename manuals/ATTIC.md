# ATTIC

A chain of up to six modules that make and transform sound, brought to life by modulators wired to their values.
ATTIC follows INA GRM's GRM Tools Atelier in how it works and sounds, but you don't draw the wires: recipes,
variations and the X gestures make the patches, and you then edit what they made. It is on the home screen's second
page, after PARLIAMENT.

<img src="assets/screens/attic-chain.png" width="1024" height="768" alt="ATTIC's CHAIN page: GEN, RINGS and TIME as tiles, the RINGS units as discs on the field, the modulators at the right with their threads" loading="lazy">

ATTIC starts with a patch drawn from any recipe, stopped. Leaving ATTIC and coming back, or restarting, gives a new
one. Nothing is kept unless you save a session.

## The chain

A patch is a chain of **modules** run in series, left to right, and a set of **modulators**. The first module
usually makes the sound; the ones after it transform what reaches them.

- **Sources** make sound: **GEN** (oscillators) and **PLAY** (a sound from the card). A source further down the
  chain is never fully wet: it is drawn to layer over what reaches it, ride it (its oscillators follow or duck the
  sound coming in) or lead with the chain under it.
- **Processors** transform sound: COMB, BAND, PITCH, TIME, GAIN, HOLE, CLONE, PHASE, DIST, CRUSH, FILTER, SHIFT,
  FREEZE, RINGS, WARPS, XR, MELT, MINCE, VIBRA and 914 (see [Modules](#modules)).
- **Modulators** make control signals: DRIFT, STRIKE, MACRO, LFO, FOLLOW, STEPS and CHAOS, up to twelve in a patch. Their wires reach
  values of the modules and of other modulators.

The chain holds up to six modules. What they may cost together is limited too (see [CPU](#cpu)).

## Units and channels

Most modules hold several **units**: GEN's oscillators, COMB's resonators, TIME's taps, HOLE's delay lines. Each unit
has its own values (its pitch or time, its level, its spread) and the module has its global values, shared by all its
units.

ATTIC thinks in **channels**. It runs one channel for each channel the outputs play, up to eight, as the SPEAKERS tab
sets them (see [The SPEAKERS tab](#the-speakers-tab)). On the headphone jack or the speaker alone there are two. An
Elektron OUTBOX 8 or a second Bluetooth speaker brings more.

Units are laid out on the channels in turn: with more channels than units a unit plays on several, with more units
than channels they share one. A unit's **SPREAD** decides how far it reaches the other channels: at 0 it plays only on
its own, at the top on all of them.

With more than two channels, every draw (a new patch, hold X on a module, a module added or replaced) switches units on
until each speaker has one of its own, as far as the module holds units and the CPU allows. CLONE, PHASE, XR, MELT and
MINCE count a unit for each pair of channels. A unit switched on this way takes a neighbour's values, its place moved a
little, and its modulation. Speakers added while a patch plays do the same to it, and the sources are trimmed so it
stays as loud.

Each unit is drawn in the colour of the speaker it ends up on: its channel is followed through its module's route and
every module after it. The colours are the same as on the SPEAKERS tab: 1 green, 2 red, 3 blue, 4 yellow, 5 cyan,
6 magenta, 7 orange, 8 white.

## The CHAIN page

The modules are tiles across the top, joined left to right, each with a pip for every unit (lit when the unit is
on). After them is a bin, **CLEAR**. Below the tiles is the selected module's **field**, and below the field a
**strip** of its values. The modulators are a column of dots at the right of the field, each pulsing with its output.

**The field** shows the module's units as discs that move as they are modulated. Across is the unit's pitch or time,
up is its level; the disc's size and the ring around it (its halo) show two more values, usually a decay or depth and
the SPREAD. A modulator's threads run from its dot into the discs it moves; a thread into a global value lands in the
field's top left corner. A lamp at the field's top right is lit while ATTIC plays. GAIN has no units: its field is one
disc sized by its GAIN. On the Brick Pro the right stick's knob sits above the modulators (see
[The right stick](#the-right-stick-brick-pro)).

UP / DOWN move between three kinds of row:

1. **The chain.** LEFT / RIGHT choose a module; the strip names it, its recipe and how many units are on.
   Enter goes down to its global values.
2. **GLOBAL.** The module's own values.
3. **The units**, one row each, the unit ringed on the field. Only the units switched on are visited; hold SHIFT
   while pressing UP / DOWN to visit the ones off too.

On a GLOBAL or unit row the strip shows the values as big bars, five at a time, the chosen one framed.

| To | Do this |
| --- | --- |
| Change the value chosen (1 % of its travel a click) | LEFT / RIGHT |
| Change it ten times further | FUNC + LEFT / RIGHT |
| Choose another value in the strip | SHIFT + LEFT / RIGHT |
| Choose the previous value in the strip | SHIFT + B |
| Switch a unit on or off | Enter on its row |
| The previous, next module (on MODULATORS, modulator) | F1, F2 |
| Undo, redo | FUNC + F1, FUNC + F2 |
| Bypass the module, or bring it back (its tile dims and is crossed) | Y |
| The module's LEVEL or MIX (and a source's SEND, and PLAY's SAMPLE) | B |
| Move the module one place along the chain; its wires go with it | SHIFT + F1 / F2 |
| Add a unit to the module, drawn as its recipe would draw one | FUNC + RIGHT |
| Remove a unit at random (never the last) | FUNC + LEFT |
| Add a module at the end of the chain (the kind picker) | FUNC + UP |
| Remove the selected module: REMOVE? asks, Enter removes, any other button keeps it | FUNC + DOWN |
| Remove the selected module at once | SHIFT + Enter on the chain row |
| Replace the selected module with another kind (the kind picker) | SHIFT + hold B |
| Empty the chain: modules, modulators and wires all go | Enter on CLEAR |
| The MODULATORS page; A again returns | A |
| Back to the chain row, closing whatever is open | Back (L2) |
| One step back: a question, the picker, the LEVEL panel, another page, then from a unit row to GLOBAL to the chain | Home (R2) |

FUNC + RIGHT and LEFT work on the chain row and on GLOBAL. A unit added is placed clear of the others across the
field, at a level near theirs, and the modulators that move its neighbours move it too, each with its own depth.

<img src="assets/screens/attic-unit.png" width="1024" height="768" alt="A RINGS unit chosen: the unit ringed on the field and its values in the strip, DAMPING framed" loading="lazy">

<img src="assets/screens/attic-global.png" width="1024" height="768" alt="HOLE's global values: ALGORITHM CACTUS, REGEN, MIX, FREEZE and CROSSFEED" loading="lazy">

### LEVEL, MIX, SEND and SAMPLE (B)

**B** opens the selected module's one setting as a big slider:

- **LEVEL** for the sources (GEN, PLAY), GAIN, CLONE and PHASE;
- **MIX**, dry against wet, for the other processors.

LEFT / RIGHT change it (FUNC: ten times further). On GEN and PLAY the panel has a second row, **SEND**, the source's
send into the master REVERB. UP / DOWN move between the rows. B, Enter, Back or Home close the panel.

On a PLAY there is a third row, **SAMPLE**. A PLAY that is drawn still starts with a sound picked at random from the
card's HARVESTER library. On SAMPLE, LEFT / RIGHT walk the library in order (FUNC: ten at a time), and the new sound is
heard at once: the module crosses over to it in 200 ms. The panel shows the sound's name, its place in the library and
its shape. Without HARVESTER sounds on the card the row is not there. The sound belongs to the module, so snapshots,
sessions and undo hold it.

<img src="assets/screens/attic-level-send.png" width="1024" height="768" alt="B on a GEN: its LEVEL and SEND as big sliders over the CHAIN page" loading="lazy">

### The kind picker

FUNC + UP (add) and SHIFT + hold B (replace) open the kind picker: the kinds as cards, three across, the
rows scrolling. The cross chooses one, Enter adds it or puts it in the place of the selected module, Back or Home
close the picker. The new module is drawn as the current recipe would draw it, and its route to the speakers is drawn
with it (see [ROUTING](#routing)). When replacing, choosing the kind the module already is says SAME KIND. The chain
holds six modules at most: a seventh says CHAIN FULL.

<img src="assets/screens/attic-picker.png" width="1024" height="768" alt="The kind picker over the CHAIN page: GEN, COMB, BAND, PITCH, TIME, PLAY, GAIN, HOLE and CLONE cards" loading="lazy">

## The MODULATORS page (A)

One row per modulator: its name, a trace of its last moments of output, and its destinations as chips (a module,
its number and the value it moves, with X2, X3 and so on when it moves that value on several units). The chosen
modulator's values are in the strip below. **-** and **+** sit at the top right.

- UP / DOWN choose a modulator; past the last one are - and +.
- LEFT / RIGHT change the value chosen (FUNC: ten times further). SHIFT + LEFT / RIGHT, B or SHIFT + B choose
  another value.
- **-** removes the modulator the cursor was on last (its row is framed in red), with its wires.
- **+** opens a picker of the seven kinds. The new modulator's threads go into the module selected on the
  CHAIN page.
- **Hold X** draws the chosen modulator anew, its values and its threads: its old wires go, and new ones go into one
  module, on one to all of its units.
- **FUNC + hold X** here varies only the modulators and their wire depths; the modules stay as they are.
- A or Back returns to the CHAIN.

<img src="assets/screens/attic-modulators.png" width="1024" height="768" alt="The MODULATORS page: a STRIKE with its trace and its destination GEN1 GAIN, and its values below" loading="lazy">

### The seven kinds

| Modulator | What it makes | Its values |
| --- | --- | --- |
| DRIFT | Random steps joined by shaped ramps, bipolar | FREQ (0 to 200 Hz), AMP, EASE (smooth to jumping; negative holds, then jumps), PERIODICITY (random to strictly rising and falling), SLANT (rise against fall), JITTER (the timing of the steps), RUN, POLYADIC |
| STRIKE | An envelope, struck | TRIGGER, TIME (to 60 s), SLANT, AMPLITUDE, DELAY (to 30 s), REPEATS (1 to 16, inside TIME), EASE, HOLD, CHANCE, INF REPEAT (repeats for ever: an LFO), POLYADIC |
| MACRO | A macro with a memory | AMP (the value), DELAY (to 20 s), SMOOTH (to 60 s), SKEW (rise against fall), LOOP (echoes its past movements; at the top, for ever), RUN, POLYADIC |
| LFO | A steady wave, bipolar | RATE, WAVE (SINE, TRIANGLE, SQUARE, SAW UP, SAW DOWN), AMP, PHASE, SPREAD (how far apart the copies of a POLYADIC one start), POLYADIC |
| FOLLOW | The patch's own loudness | AMP (negative: louder turns it down), FLOOR (what counts as silence), ATTACK, RELEASE, POLYADIC |
| STEPS | Up to eight values in turn | RATE, COUNT (2 to 8), GLIDE, AMP, STEP 1 to 8, POLYADIC |
| CHAOS | A swing that never repeats itself (Lorenz's attractor) | SPEED, AMP, CHAOS (a steady swing to a wild one), POLYADIC |

DRIFT, STRIKE and MACRO were called AGITATION, PEAK and CONTROL before build 219. The recipes draw only those three. The
other four come in when you add one with +, or when you draw a modulator anew with X held.

**POLYADIC** is what makes ATTIC's patches swarm rather than pulse together. With it on, a modulator wired to several
destinations runs a separate copy for each: one DRIFT on the levels of six oscillators gives six different
movements, sharing only its rate and shape. With it off, every destination moves as one.

Each wire has its own depth, from -200 % to +200 %. Several wires into one value add up, and the sum is kept within
the value's range. The wires are not edited by hand: they come from the draws, and FUNC + hold X on this page draws
their depths again.

Modulation is worked out once every 64 samples, about 690 times a second. This is why a fast DRIFT (tens of Hz and
up) on a level gives grit rather than a tremolo: it moves in small steps, as Atelier's does.

## Drawing

Every draw is played for a few seconds in the background before you hear it, and levelled to a common loudness. A
draw that comes out silent, runs away or is still growing is drawn again. While one is being worked out the screen says
DRAWING; one draw at a time.

| To | Do this |
| --- | --- |
| The selected module drawn anew in its kind: its units, its values and the wires into it | Hold X (CHAIN) |
| The chosen modulator drawn anew, with its threads | Hold X (MODULATORS) |
| A whole new patch from any recipe, with a different chain of kinds whenever one can be found | SHIFT + hold X |
| A variation inside the recipe: every value moved a little, the chain and its kinds kept | FUNC + hold X (CHAIN) |
| The modulators and their depths varied, the modules kept | FUNC + hold X (MODULATORS) |

A popup names what was drawn: NEW PATCH and its recipe, or the module or modulator with NEW. How a draw comes in while
ATTIC plays is set by the **RANDOMIZATION** time on SETTINGS' MORPH tab (see [The MORPH tab](#the-morph-tab)). At OFF,
where it starts, the new patch is started a third of a second early and crossfaded in over 200 ms, at about the
loudness of the one it replaces, so there is never a gap. With a time set, the draw morphs in over that time, as a
snapshot does.

Draws are undo steps, like any edit. Undoing while the screen still says DRAWING drops that draw.

### Recipes

A recipe sets the chain, how many units each module has, the ranges of their values, and which modulators wire to which
values at which depths. They are drawn the way Atelier's own factory patches are made. The recipe of the patch is named
on the chain row's strip.

| Recipe | What it draws |
| --- | --- |
| SWARM | GEN alone: many oscillators, polyadic DRIFTs on nearly everything |
| CASCADE | GEN after GEN, the later oscillators following or ducking the earlier ones, then COMB or BAND |
| STRIKE | An impulse train or a gated GEN, at a distance through GAIN, striking COMB resonators |
| CLOUD | A few voices through PITCH's granular clouds and a tape |
| SEQUENCE | STRIKEs with CHANCE and REPEATS playing gated oscillators, a tape behind them |
| TAPE | A sparse source in tape spaces |
| RESONANT SAMPLE | PLAY's heads over a sound from the card, through COMB or BAND |
| HOLE, HOLE DRONE, HOLE HITS, HOLE PAIR, HOLE SAMPLE | A sparse source, a held chord, strikes, two HOLEs in a row, or a sound, into HOLE |
| CLONE, CLONE PAIR, CLONE SAMPLE | Pulses, a moving chord or a sound into CLONE (PAIR: two CLONEs on one tempo) |
| PHASE, DIST, CRUSH, FILTER, SHIFT, FREEZE, RINGS, WARPS, XR | Material chosen for that module (chords, clusters, struck pulses), then the module, now and then a space after it |
| MELT, MINCE | Material into MELT's lines (bands echoing at different delays, tilted sweeps, pitches smeared over time, the whole band in canon) or into MINCE's holds (both halves held, the pitches or the amplitudes held, very short frames, a second sound crossed in) |
| VIBRA | Strikes or a chord into one to six resonators on the patch's notes, the models one for all, a family or each its own |
| 914 | Noise, a chord or strikes through a bank drawn as a contour, a few formants, a comb, bands shared out over the speakers, or a few narrow enough to ring |
| 914 CHASE | The bank closed, a STRIKE opening each band in its own time, mostly on a speaker each |
| PHASE SAMPLE, DIST SAMPLE … 914 SAMPLE | The same with a sound from the card |

A space, in these recipes, is a TIME, a HOLE or an XR closing the chain. Where CASCADE, CLOUD, TAPE, RESONANT SAMPLE
and the HOLE recipes end in a BAND, about a third draw a 914 there instead, and DIST, CRUSH, PHASE, VIBRA and FREEZE
SAMPLE now and then get a 914 before their module. The recipes that need a sound (RESONANT SAMPLE and every SAMPLE
recipe) are drawn only when there are HARVESTER sounds on the card.

## Modules

Each module below with what it does, its main controls, and what the field shows (across, up, the disc's size, its
halo). Values not named here are in the strip, under the names the screen gives them.

### GEN

A bank of up to 16 oscillators. Each mixes a sine, a triangle, a rectangle and noise, and each of the four has a
timbre: the sine's MORPH is phase modulation, the triangle's goes from saw to triangle, the rectangle's narrows the
pulse down to a one-sample click, the noise's goes from low-pass to a resonant band. **RATIO** multiplies every pitch,
down to 0 (sub-audio: impulse trains). **ENVELOPE FOLLOW** makes each oscillator's level follow the sound reaching
GEN (positive) or duck under it (negative); **REACTIVITY** is how fast, and **BANDWIDTH** narrows what each one listens
to towards its own pitch, which makes a vocoder. **MIX** is the input against the oscillators.

- Units: PITCH (a note), GAIN, SPREAD.
- Field: PITCH across, GAIN up, SPREAD as the halo.
- B: LEVEL (GLOBAL GAIN) and SEND.

### PLAY

Up to 16 playheads over one region of a sound from the card's HARVESTER library (up to 60 s of it is loaded). Each
head has its own START and PITCH and plays the region at the module's **RATE** (negative: backwards). **REGION
POSITION** and **REGION DURATION** set the stretch played; the **ENVELOPE** values (FADE, SLANT, EASING, DECLICK) shape
each pass; **LOOP** repeats it.

- Units: PLAY, START, PITCH, GAIN.
- Field: START across, GAIN up.
- **LOAD**, the first value in the strip, opens the card's samples by group and folder, as GRANOLA's picker does. Left / right
  change group or folder, up / down choose, Enter opens a folder. The sample under the cursor is heard in the module while ATTIC
  plays. **Enter** keeps it, and **Back** closes the picker and puts the old sample back. NONE leaves PLAY with no sample.
- **RECORD** is a button. Enter on it records what reaches PLAY from the modules before it, and Enter again stops. A take
  lasts up to a minute. It goes to the card, in `AMALTHEA/SAMPLES/ATTIC`, and PLAY plays it at once. A PLAY that is first
  in the chain has nothing before it, so it records silence.
- B: LEVEL, SEND and SAMPLE (the sound played, see [LEVEL, MIX, SEND and SAMPLE](#level-mix-send-and-sample-b)).

### COMB

Up to 16 tuned resonators, the struck-string and metal sounds of the chain. **DECAY** runs to 20 s, and at 20 s a
resonator rings for ever. **DAMPING** goes from metallic to pure, **INHARMONICITY** bends the partials away from
harmonic, **POSITION** is where the resonator is picked up (at the top, odd harmonics only). TRANSPOSE and DECAY SCALE
move every resonator at once.

- Units: PITCH, DECAY, GAIN.
- Field: PITCH across, GAIN up, DECAY as the size.
- B: MIX.

### BAND

Up to 16 band filters, linear phase, all of them in one FFT a channel. A unit's **WIDTH** is in semitones, and a
negative width makes a notch. SLOPE, BUMP and TRANSPOSE act on every band. BAND delays the sound by about 45 ms (its
FFT frame), the dry with it.

- Units: PITCH, WIDTH, GAIN.
- Field: PITCH across, GAIN up, WIDTH as the size.
- B: MIX.

### PITCH

Up to 8 granular pitch shifters, each with its own delay and buffer. A unit shifts by up to two octaves either way,
after a **DELAY** of up to 5 s, and can be held (**FREEZE**). **WINDOW** is the grain length (4 ms to 2 s), **DETECTION**
lines grains up with the sound (at 0, a rougher, amplitude-modulated sound), **FEEDBACK** sends the output back in, and
**ROTATE** sends that feedback to the next channel, so a shift climbs round the speakers.

- Units: PITCH, DELAY, GAIN, FREEZE.
- Field: PITCH across, GAIN up.
- B: MIX.

### TIME

A tape of about 12 s a channel, read by up to 32 taps, each with its own band-pass (**CUTOFF**). **TRANSPORT SPEED**
slows the tape (slower is darker and rougher), **DELAY SCALE** stretches every tap's time, **FEEDBACK** is soft-clipped
and can **ROTATE** across the channels, **TRANSPOSITION** repitches what the taps read.

- Units: DELAY, CUTOFF, GAIN.
- Field: DELAY across, GAIN up.
- B: MIX.

### GAIN

Loudness as distance. Turning **GAIN** down darkens the sound, delays it by up to 50 ms and brings in two reflections
through a small diffuser, as a sound moving away would. **MUFFLE** sets how much it darkens and **ECHO** how much delay
and reflection it gains. Moving GAIN glides the delay, so a modulated GAIN gives a Doppler shift. **TRIM** adds level
on top. No units.

- Field: one disc, sized by GAIN.
- B: LEVEL.

### HOLE

Audio Damage's Other Desert Cities, recreated. Its **ALGORITHM** is one of six delays: SHORES (stereo, saturated,
filtered, with crossfeed), MECCA (reverse), CACTUS (varispeed tape loops), THERMAL (up to 16 taps a line), MIRAGE
(rotating heads) and SKY VALLEY (granular pitch). The strip shows only the current algorithm's controls, and changing
the algorithm clears the tape. **REGEN** is the feedback, **FREEZE** holds the loop, and the **DIFFUSE** values feed a
diffuser after the delays.

- Units: up to 8 delay lines (the plug-in has two), each with DELAY (1 ms to 2 s), GAIN, SPREAD, and SPEED (CACTUS,
  MIRAGE) or TAPS and tap levels (THERMAL).
- Field: DELAY across, GAIN up, SPREAD as the halo.
- B: MIX.

Most HOLE draws start from one of the plug-in's 106 factory presets.

### CLONE

Audio Damage's Replicant 3, recreated: a tempo-synced repeater. A unit's sequencer (**DIVISIONS** steps across a bar,
each lit or not, with **SELECTED** and **SEQ RANDOM** chances) captures a slice of what it hears, **SIZE** long (1/128
to 1/1 of a bar, shaped by **SIZE MODE**: dotted, triplet and so on), and repeats it **REPEATS** times, panned, forward
or reversed. Each slice draws its effects by their chances: RING, STUTTER, REDUKT and the swept filters. **MODE** is
MIX (input and repeats), DUCK (the input away while repeating) or SEND (repeats only). A shared delay takes the slices
drawn for it (**DELAY CHANCE**).

- Units: up to 8 repeaters, each on a pair of channels, with its own SIZE, REPEATS, direction, PAN, PAN SPEED, steps
  and chances.
- Field: SIZE across, GAIN up, REPEATS as the size, SPREAD as the halo.
- B: LEVEL.

On its own, CLONE plays at its **TEMPO** (60 to 200 BPM), its bar starting when ATTIC starts. In a PARLIAMENT seat it
follows PARLIAMENT's tempo.

CLONE draws start from Replicant's 59 factory presets.

### PHASE

Audio Damage's PhaseThree, recreated: two phasers, A and B, swept by two generators. GEN1 and GEN2 are SQUARE or SINE;
**A SWEEP** and **B SWEEP** choose what moves each phaser, **A STAGES** and **B STAGES** are six or twelve, **B INPUT**
sets how the two are joined (in parallel on the two sides, both from the left, or B after A).

- Units: up to 8 whole PhaseThrees, each on a pair of channels, with its own GEN1 RATE, GEN2 RATE, DEPTH A, DEPTH B,
  GAIN and SPREAD.
- Field: GEN1 RATE across, GAIN up, DEPTH A as the size, SPREAD as the halo.
- B: LEVEL.

PHASE draws start from PhaseThree's 14 factory presets most of the time.

### DIST

Biztortion's distortion chain as units. Each unit filters a band around its **PITCH** (**WIDTH** semitones wide, cut at
the module's **SLOPE**, with a **PEAK** to drive into), then **DRIVE**, a waveshaper (TANH AMP and TANH SLOPE, SINE AMP
and the unit's SINE FREQ, which folds), **SYMMETRY** about **BIAS**, a hard clip, and an optional **SLEW** limiter.
More units than channels make a multiband distortion.

- Units: up to 8: PITCH, WIDTH, DRIVE, GAIN, SPREAD, SINE FREQ.
- Field: PITCH across, GAIN up, DRIVE as the size, SPREAD as the halo.
- B: MIX.

### CRUSH

Sample-rate reduction and bit crushing: the TRACKER's CORROSION and Airwindows' BitGlitter in one module. **GLITTER**
blends them: at 0 CORROSION alone, at the top BitGlitter alone, whose second hold at the golden ratio of the rate adds
inharmonic aliases. DRIVE, ASYMMETRY, SLEW and TONE are shared.

- Units: up to 8 crushers: RATE (100 Hz to 44.1 kHz), BITS (1 to 16, smooth in between), JITTER, GAIN, SPREAD.
- Field: RATE across, GAIN up, BITS as the size, SPREAD as the halo.
- B: MIX.

### FILTER

The platform's multimode filter as units: LOW PASS, BAND PASS, HIGH PASS, NOTCH, ALL PASS or PEAK, each unit its own
**MODE**. **RES** goes from 0.5 to 40, so a filter can ring for a modulator to sweep. **DRIVE** pushes the input into
it.

- Units: up to 8: PITCH (the cutoff as a note), RES, MODE, GAIN, SPREAD.
- Field: PITCH across, GAIN up, RES as the size, SPREAD as the halo.
- B: MIX.

### SHIFT

A frequency shifter and a ring modulator in one. A unit shifts by **HZ** (0.1 to 2000 Hz). **SIDE** at UP shifts
up, at DOWN shifts down, and at RING gives both sidebands: ring modulation with no carrier heard. **DIODE** turns the
ring part into a diode ring; **FEEDBACK** and **TIME** (2 ms to 0.5 s) send the output back in, shifted again each
pass, for the barber-pole spirals.

- Units: up to 8: HZ, SIDE, GAIN, SPREAD.
- Field: HZ across, GAIN up, SIDE as the size, SPREAD as the halo.
- B: MIX.

### FREEZE

A spectral freeze and smear. A unit lags every partial by **SMEAR** (to 30 s): a spectral sustain. **FREEZE** holds the
spectrum as it is for as long as it is on (a STRIKE wired to it catches moments), **SHIFT** moves the held spectrum in
semitones, **DRIFT** scatters its phases into a wash. **LOW** and **HIGH** set the band held. FREEZE delays the sound by
one frame, 46 ms, the dry with it.

- Units: up to 8: SMEAR, FREEZE, SHIFT, DRIFT, GAIN, SPREAD.
- Field: SHIFT across, GAIN up, SMEAR as the size, SPREAD as the halo.
- B: MIX.

### RINGS

Mutable Instruments Rings' resonators, with the patch as their exciter. **MODEL** is MODAL (a bank of up to 64 modes:
bells, bowls, bars) or STRING. **STRUCTURE** stretches the partials, **POSITION** is where they are picked up, **MODES**
(8 to 64) is the bank's resolution and its CPU cost. Units on one channel ring together as a chord.

- Units: up to 8: PITCH, DAMPING, BRIGHTNESS, GAIN, SPREAD.
- Field: PITCH across, GAIN up, DAMPING as the size, SPREAD as the halo.
- B: MIX.

### WARPS

Mutable Instruments Warps' cross-modulation between the patch's own channels. On each of its channels, a unit takes
that channel as the carrier and the one **PARTNER** places along as the modulator. **ALGO** sweeps through XFADE, FOLD,
DIODE, RING, XOR and COMPARE, with the blends between neighbours (shown as, for example, DIODE>RING). In stereo a unit
modulates each side with the other.

- Units: up to 8: ALGO, TIMBRE, PARTNER, GAIN, SPREAD.
- Field: ALGO across, GAIN up, TIMBRE as the size, SPREAD as the halo.
- B: MIX.

### XR

Rob Jackson's AuDelay, recreated: delays of 0.2 to 16 s. Three echoes at golden-ratio times feed three loops, so the
rhythms never settle on a grid. **DENSITY** brings in the second and third streams and, past 75 %, lets the loops feed
each other into a grainy wash. **REGEN** is how long they last (it never runs away), **MOD** a slow chorus that builds
over the repeats, **PAN** swings each loop across, **LO-FI** goes from clean through warm to a crushed "oil can".
Moving TIME while the loops sound glides the heads like tape.

- Units: up to 4, each a whole AuDelay on a pair of channels: TIME, DENSITY, REGEN, LO-FI, MOD, PAN, MIX.
- Field: TIME across, the unit's MIX up, REGEN as the size, DENSITY as the halo.
- B: MIX (ATTIC's, over the whole module).

XR is limited to four units because each holds 48 s of delay memory, about 17 MB.

### MELT

GRM Tools' Fusion, recreated. MELT keeps the last ten seconds of the sound as spectra, and up to eight players read
that memory along lines drawn across time and frequency.

A player's **DELAY** (0 to 10 s) is how far back the middle of its line reads, **FREQUENCY** is where that middle sits
in the band, and **LENGTH** is how long the line is (at the top, the whole band). **ANGLE** tilts it. At 0 every
frequency is read at the same delay, so a long line is an echo and a short one the echo of a band. Tilted, the lows and
the highs come from different times, and near 90 degrees one narrow band is read from many moments at once.
**FEEDBACK** writes what a player reads back into the memory; a bin that is already loud takes none, so it never runs
away in one leap.

**SIZE** is the frame, 256 to 131072 samples. Short frames keep the attacks, long ones melt them. A new SIZE empties
the memory. **SMOOTH** fades the ends of the lines, and **OUT** is the module's level. MELT delays the sound by about
one frame, the dry with it, and a little more at the longest sizes.

- Units: up to 8 players: DELAY, FREQUENCY, LENGTH, ANGLE, GAIN, FEEDBACK, PAN, WIDTH. They play on pairs of channels,
  each pair with a memory of its own.
- Field: DELAY across, FREQUENCY up, each player drawn as its line.
- B: MIX.

MELT takes about 23 MB of memory in stereo and 80 MB on eight channels.

### MINCE

GRM Tools' Grinder, recreated. MINCE takes the sound apart into the amplitude and the frequency of every bin, and holds
the two separately.

**AMPLITUDE** and **FREQUENCY** set how long each half is held: at 0 it follows the sound at once, at the top it stays
as it is for ever. Holding the frequencies alone puts the sound's movement on fixed pitches. Holding the amplitudes
alone leaves a wash that the pitches run through. With both at 0 the sound comes back as it was.

**SIZE** is the frame, 4 to 8192 samples. The shortest grind the sound into noise, the longest smear it. **SAMPLE**,
while on, lets a new spectrum in whatever the holds say, so a STRIKE wired to it catches moments.

**AUX** crosses in a second sound, taken apart the same way: OFF, SOUND (one from the card, played by the module's
SOUND, LOOP, BEGIN, END and RESTART values) or CHANNEL (the channel **NEXT** places along). **DEPTH** is how much of
it, **AUX GAIN** its level, and **BALANCE** what it gives: at 0 its pitches, at the top its amplitudes.

- Units: up to 4, each on a pair of channels: AMPLITUDE, FREQUENCY, SIZE, SAMPLE, GAIN, AUX, NEXT, BALANCE, DEPTH,
  AUX GAIN.
- Field: FREQUENCY across, AMPLITUDE up, SIZE as the size.
- B: MIX.

### VIBRA

Eleven resonators played by whatever reaches them, as RINGS is, after Audio Damage's Tessera. Each unit has its own
**MODEL**, so a chord can be a string, a bell and a membrane:

- **KARPLUS**, a plucked string that saturates early, and **STRING**, a stiff string with a pickup;
- **BAR** (free at both ends), **TUNED BAR** (undercut, as a marimba's) and **CLAMPED** (held at one end);
- **GLASS**, **BOWL**, **MEMBRANE**, **BELL** and **PLATE**;
- **TUBE**, closed at one end, odd partials only.

**DECAY** (50 ms to 20 s) is the time to fall by 60 dB. **DAMPING** is how much sooner the treble goes, so with high
DAMPING a string falls sooner than DECAY says. **BRIGHTNESS** balances the low and high partials. Every loop saturates
softly, so a tone that lands on a resonance is held. A change of MODEL fades the old resonator out and starts the new
one empty.

For the whole module: **STIFFNESS** stretches a STRING's partials upward and **POSITION** is where it is picked up; both
show only while a unit is a STRING. **BANDWIDTH** (4 to 400 Hz) is the width of a body's partials, shown only while a
unit is a body; narrow ones speak slowly. **DIFFUSION** smears the strike, **INPUT** drives the resonators (high, the
loops saturate), and **TRANSPOSE** moves every pitch.

VIBRA has no motion engines of its own. ATTIC's modulators do that work: a STRIKE on the units' GAIN lets them through one
by one.

- Units: up to 8: PITCH, MODEL, DECAY, DAMPING, BRIGHTNESS, GAIN, SPREAD.
- Field: PITCH across, GAIN up, DECAY as the size, SPREAD as the halo.
- B: MIX.

### 914

A fixed filter bank of fourteen bands, after Moog's 914: a low pass at 80 Hz, band passes at 125, 175, 250, 350, 500,
700 Hz, 1, 1.4, 2, 2.8, 4 and 5.6 kHz, and a high pass at 8 kHz. Each band is a unit, and its only value is its
**GAIN**. Enter on a band opens or closes it. All fourteen are open in a new 914.

**TRANSPOSE** moves the twelve band passes together, up to two octaves either way; the two ends stay. **BANDWIDTH** is
in octaves, from a ringing line (0.03) to wide bands that overlap (1); narrow bands are brought up, so noise through the
bank keeps its loudness. **DRIVE** saturates each band by itself, so the bands don't intermodulate, and at 0 dB the bank
is clean. **SPREAD** at the top gives every channel the whole bank; at 0 the bands are shared out over the speakers (in
stereo the odd ones left and the even ones right).

- Units: 14 bands: GAIN.
- Field: a fader for each band, its frequency under it, in the colour of the speaker it plays on. LEFT / RIGHT on a
  band's row move its fader.
- B: MIX.

## The master REVERB

One reverb serves the whole ATTIC (the TRACKER's TAL reverb, with GRANOLA's settings). The sources feed it through
their **SEND** (B on GEN or PLAY); the processors have no send. A source's send is taken after its routing, so the
reverb comes back from the speakers the sound went to. After STOP the reverb rings on until its tail is gone.

Nothing drawn sends to the reverb: every source in a new patch starts with SEND at 0, and the reverb is added by hand.
A SEND you have set stays when its module is drawn again or the patch is varied. A whole new patch (SHIFT + hold X)
starts with none.

Its controls are on the SETTINGS page's **VERB** tab: DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL, 0 to 100 %.
UP / DOWN choose one, LEFT / RIGHT change it (SHIFT or FUNC: by ten). The reverb is saved with the session and held in
every snapshot.

<img src="assets/screens/attic-settings-reverb.png" width="1024" height="768" alt="SETTINGS, REVERB tab: DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL" loading="lazy">

## SETTINGS (FUNC + Bank)

FUNC + Bank, or Enter on the SESSIONS page, opens SETTINGS. F1 / F2 change the tab: **SETUP**, **MORPH**, **VERB**
(the master REVERB, above) and **SPKR** (SPEAKERS). UP / DOWN choose a field, LEFT / RIGHT change it (SHIFT or FUNC:
ten times further). Enter returns to the CHAIN.

The SETUP tab:

| Field | What it does |
| --- | --- |
| OUTPUT | ATTIC's output level, 0 to 100 % (80 % to begin with) |
| ROUTING | How each module's channels are sent to the speakers (below) |

### ROUTING

Each module has a route: which speaker each of its channels lands on. It is drawn whenever the module is drawn (a new
patch, a variation, hold X, a replacement, an addition), and the change is crossfaded over 30 ms. ROUTING sets how free
those draws are:

- **FIXED:** each channel on its own speaker.
- **NEAR:** neighbouring channels swapped now and then.
- **ROTATE:** every channel moved along by the same step.
- **RANDOM:** any channel to any speaker.

New sessions start on RANDOM, so even in plain stereo left and right fall differently from module to module.
Changing ROUTING, or the speakers there are, draws every route again. Routes are not set by hand.

### The MORPH tab

Two times, each from OFF to 60 s, and a switch. They belong to the session, not to the snapshots, so recalling a
snapshot never changes them.

| Field | What it does |
| --- | --- |
| SNAPSHOTS | How long a recalled snapshot takes to arrive (1 s to begin with) |
| RANDOMIZATION | How long a draw takes to arrive: hold X on a module or a modulator, FUNC + hold X, SHIFT + hold X (OFF to begin with) |
| PITCH GLIDE | Whether pitches slide during a morph (OFF to begin with) |

Adding, removing or replacing a module, a unit or a modulator is always immediate, and so is undo.

**A morph works module by module**, in one engine. A module both patches have (the same kind in the same place) goes on
running: its values glide and its tails are not cut. A module only the old patch has fades out, and one only the new
patch has fades in, one after another, each overlapping the next by half, so the changes are spread over the whole
time. Modulators and their threads do the same: old threads sink to nothing, new ones rise from it. The levels, OUTPUT
and the master REVERB glide with the rest.

Half way there are hybrids of the two patches, at a level nobody has checked; the limiter holds the peaks. A value
edited during a morph is heard at once and the rest goes on. Another recall or draw goes on from what is sounding.

**PITCH GLIDE** decides what happens to a module whose notes differ. Off, no pitch slides: that module fades out as it
is while the new one fades in. On, its notes slide to their new places. A delay time, a playing rate and a resonator's
inharmonicity count as pitches here, because moving them moves the pitch. Filter cutoffs (BAND, FILTER, DIST) always
sweep.

### The SPEAKERS tab

The SPKR tab lists every output there is and the channel each one plays:

- **BRICK** L and R: the jack, or the speaker when nothing is plugged in. Always listed.
- **OUTBOX 8**: its eight outputs, while one is connected and streaming. How to connect it is in
  [GRANOLA](granola.html).
- **Bluetooth**: a left and a right output for each speaker playing, shown by its name. Up to two speakers play at
  once (see the [manual](manual.html#bluetooth-speakers-and-headphones)).

UP / DOWN choose an output, LEFT / RIGHT change its channel: OFF, then 1 to 16. Several outputs can play the same
channel, and all the outputs play at once. Each output shows its channel in the channel's colour, with its level under
it. ATTIC plays one channel for each channel some output plays, up to eight, and its units are laid out over them.

An output you haven't set takes a default: BRICK L and R are 1 and 2, a Bluetooth speaker playing alone is 1 and 2,
and every other output takes the next free channel from 3 (the OUTBOX's outputs first, then the speakers in the order
they connected). The first change made by hand writes down every output's channel, so the others stay where they were.
The settings are saved with the session, and a Bluetooth speaker keeps its channels from session to session.

**ALIGN** is the last row. Bluetooth plays about 0.2 s late, because of how Bluetooth audio is buffered. With ALIGN on
(50 to 500 ms, 200 to begin with) the BRICK and the OUTBOX wait that long, so everything plays together. With ALIGN
off the wired outputs play at once, and the BRICK goes quiet when a Bluetooth speaker plays one of its channels, so the
same sound is not heard twice, 0.2 s apart.

## Playing

**Play** starts and stops ATTIC. Stopping lets the tails ring: the sound falls 60 dB over four seconds, and the reverb
rings out after it. ATTIC's output ends in a limiter at -1 dBFS.

**SHIFT + A** arms and disarms the STUDIO recorder, as in the other appliances.

## Snapshots and sessions

**Bank: SNAPSHOTS** (64, eight rows of eight). Hold stores, tap (or Enter) recalls. A snapshot is the whole machine:
the chain, the modulators and wires, the recipe, OUTPUT, ROUTING, the master REVERB, the right stick's targets, and
whether ATTIC was playing, so recalling it also starts or stops ATTIC as it was. A stored tile shows its chain as
coloured bars and its modulators as dots, and a bar along its foot if it was stored playing.

Every recall morphs, over the SNAPSHOTS time on the MORPH tab (see [The MORPH tab](#the-morph-tab)). While it morphs,
a bar at the foot of the SNAPSHOTS page shows the slot it left, how far it has got and the slot it goes to (LIVE when it
left no snapshot).

**SHIFT + Bank: SESSIONS** (64). Tap loads, hold saves; the + above the slots gives a new session, drawn from any
recipe and stopped. Enter opens SETTINGS. A session holds the patch, its settings, the MORPH times, the SPEAKERS tab
and its 64 snapshots.

**Undo and redo** are FUNC + F1 and FUNC + F2, 30 steps back. Both keys light green while FUNC is held. SHIFT, then FUNC, held with them works too, as everywhere, and is the
way to do it in a PARLIAMENT seat, where F1 and F2 change seat. Every draw, value,
unit, module and modulator added, replaced or removed, and every snapshot recalled, is a step. Storing a snapshot is
not, so undo never takes a stored snapshot away.

To leave, hold FUNC, then SHIFT: EXIT ATTIC? and then SAVE BEFORE EXIT?, as in every appliance. The installer asks
whether to install ATTIC.

## CPU

Every module costs a measured share of the Brick's processor, per unit and per channel. Every draw (a new patch, a
variation, hold X, a module added or replaced) is kept within about half of the Brick's audio time, counted at eight
channels whatever the speakers, with the master REVERB's share taken off first. Where a draw would go over, units are
switched off until it fits. A 914 is first shared out over the channels, and loses bands only after that.

Units you add yourself (FUNC + RIGHT, or Enter on a unit that is off) are not checked against that budget. A module
filled by hand can ask for more than the Brick has, and the sound will then break up: take a few units off, or bypass
a module, to bring it back.

A morph runs the modules of one patch and only the one or two that are changing, never two whole patches. It is kept
within a limit too, so a module coming in may wait for another to leave.

The heaviest modules for their size are FREEZE (an FFT analysis and resynthesis on every channel), RINGS in MODAL with
many MODES, WARPS (four times oversampled), XR, CLONE, MELT and MINCE (most at its shortest frames). GEN, TIME, the
filters and 914 are cheap per unit.

## The DJ filter (Brick Pro)

The Brick Pro's left stick is a DJ filter: turned like a knob, counter-clockwise is a low pass and clockwise a band
pass, then a high pass. Unlocked, it filters the whole of ATTIC. Clicking the left stick locks it to the module chosen.
A source has only the sound it adds filtered; a processor has everything that leaves it filtered. Click again to
unlock; leaving ATTIC unlocks it too. The [manual](manual.html#the-dj-filter) has the details.

## The right stick (Brick Pro)

Push the right stick to its rim and turn it like a knob: 5 to 20 values of the patch move at once.

- **Click** it to draw its targets at random. **SHIFT + click** lets them go where they are, so the sound does not
  jump.
- **Turn** it to move them. A turn and a half goes from the middle to either end. Each target has its own distance and
  its own direction, so some go up while others go down. Back in the middle they are where they were.
- With fewer than five values free it takes those there are. With none it says NOTHING FREE.

The stick and the modulators never share a value. The click draws only from values no modulator moves
at that moment. Every draw that makes threads afterwards (hold X, FUNC + hold X, a modulator, a unit or a module added)
leaves the stick's targets alone, and a modulator whose module is all held goes to another module.

It can move what the modulators move, further than they do, and other continuous values of the modules (damping,
position, mix and so on). It never takes a switch, a stepped value, a module's LEVEL (GAIN's own GAIN it does), the
reverb SEND or a feedback. Bypassed modules and units that are off are left out.

On the CHAIN page a knob above the modulators shows the turn. White threads run to what it moves in the module shown,
and a white dot marks each module it moves something in. While you turn it, the knob is also drawn big in the middle of
the screen, on every ATTIC page, and goes back to its place 0.7 s after the last turn.

A value it holds can still be edited or drawn anew: the stick goes on from the new value. A module moved along the
chain keeps its targets; one removed or replaced by another kind loses them. SHIFT + hold X draws a new patch, so it
starts with none.

The targets and the turn are part of the patch, so snapshots, sessions and undo hold them. The click and SHIFT + click
are undo steps; turning is not. The stick works the same in an ATTIC seat in PARLIAMENT.

## PERFORMANCE (Brick Pro)

PERFORMANCE keeps the machine as it is, lets you change anything, then puts it back. It is worked by the side button
below the volume keys. The Brick has no such button, and a PARLIAMENT seat has no PERFORMANCE.

- **Hold the side button** to turn it on. ATTIC keeps the machine as it is at that moment, unsaved changes included,
  and opens the gate page. A red frame goes round the screen, on every page, while it is on.
- **While it is on** everything may change, on any page: draws, edits, snapshots, settings.
- **Hold it again** to turn it off. ATTIC goes back to what it kept (the patch, the recipe, OUTPUT, the MORPH times,
  ROUTING, the REVERB, the snapshots, SPEAKERS), heard over 200 ms. PLAY stays as you left it. The undo history starts
  again, so nothing done during the performance comes back.
- **Tap it** while on to open the gate page, and again to go back to the page you came from. Tapped while off, it says
  HOLD FOR PERFORMANCE.
- **Saving** while it is on saves the machine as it was before PERFORMANCE began. Loading a session ends it, with
  nothing to restore.

### The gate page

The page gates ATTIC's channels, the ones the SPEAKERS tab gives it: four speakers, four channels. With only the jack,
left and right are channels 1 and 2. A gate shuts a whole speaker, the master REVERB's return on it included.

UP / DOWN move between the rows (the channels, the MODE tiles, PACE), LEFT / RIGHT choose a tile, and X or Enter acts
on it. Back (L2) returns to the page PERFORMANCE was opened from.

- **The top row** has a tile for each channel, in its colour, as bright as its gate is open. X mutes it by hand (the
  tile is crossed out) and unmutes it. A hand mute holds whatever a MODE does.
- **The MODE tiles**, three across: X starts one, and X again draws it anew. Each tile's dots show its idea; the one
  playing shows the gates as they are.
  - **SCATTER:** one, two or three channels at a time flip at random, leaning back towards half open.
  - **VORTEX:** one channel open (two side by side with five or more) going round the speakers. It speeds up, slows
    down, now and then turns back or skips one.
  - **PAIRS:** two groups take turns: 1 3 against 2 4, or the halves, or 1 4 against 2 3. Now and then both play, and
    now and then they regroup.
  - **SOLO:** one channel at a time, jumping anywhere but where it was.
  - **SWARM:** every channel its own gate at its own pace, never all shut.
  - **BUILD:** channels open one by one until all play, stay a while, then fall back to one at once or empty one by
    one.
  - **FLICKER:** all open, then sudden bursts of fast random gating.
  - **DROPS:** all open, with short holes where everything stops at once.
  - **OPEN:** no MODE. Every channel open, hand mutes cleared.
- **PACE:** LEFT / RIGHT (FUNC: further). The mean time between moves runs from 3 s at the left to 75 ms at the right.

The timing never sits on a grid. Each wait is drawn around PACE, the pace itself drifts over seconds, and now and then
there is a stall (three to seven times longer) or a rush (a few moves four times faster). Each X also draws how soft
the gates are, within the MODE's range: opening in 3 to 23 ms, closing in 8 to 158 ms. FLICKER and DROPS are hard. At
fast paces closing is quickened, so a gate still shuts between moves.

The right stick works on the gate page as on ATTIC's others. Gates and hand mutes are never saved, in a session or in
a snapshot.
