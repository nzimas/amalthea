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
  FREEZE, RINGS, WARPS and XR (see [Modules](#modules)).
- **Modulators** make control signals: AGITATION, PEAK and CONTROL, up to twelve in a patch. Their wires reach
  values of the modules and of other modulators.

The chain holds up to six modules. What they may cost together is limited too (see [CPU](#cpu)).

## Units and channels

Most modules hold several **units**: GEN's oscillators, COMB's resonators, TIME's taps, HOLE's delay lines. Each unit
has its own values (its pitch or time, its level, its spread) and the module has its global values, shared by all its
units.

ATTIC thinks in **channels**. On the headphone jack, the speaker or Bluetooth there are two. With an Elektron
OUTBOX 8 connected there is one channel for each output with a speaker (see [The OUTBOX tab](#the-outbox-tab)).
Units are laid out on the channels in turn: with more channels than units a unit plays on several, with more units
than channels they share one. A unit's **SPREAD** decides how far it reaches the other channels: at 0 it plays only on
its own, at the top on all of them.

The channels are coloured (1 green, 2 red, and so on), and each unit is drawn in its channel's colour.

## The CHAIN page

The modules are tiles across the top, joined left to right, each with a pip for every unit (lit when the unit is
on). After them is a bin, **CLEAR**. Below the tiles is the selected module's **field**, and below the field a
**strip** of its values. The modulators are a column of dots at the right of the field, each pulsing with its output.

**The field** shows the module's units as discs that move as they are modulated. Across is the unit's pitch or time,
up is its level; the disc's size and the ring around it (its halo) show two more values, usually a decay or depth and
the SPREAD. A modulator's threads run from its dot into the discs it moves; a thread into a global value lands in the
field's top left corner. A lamp at the field's top right is lit while ATTIC plays. GAIN has no units: its field is one
disc sized by its GAIN.

UP / DOWN move between three kinds of row:

1. **The chain.** LEFT / RIGHT (or F1 / F2) choose a module; the strip names it, its recipe and how many units are on.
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
| Choose a module from any row | F1 / F2 |
| Bypass the module, or bring it back (its tile dims and is crossed) | Y |
| The module's LEVEL or MIX (and a source's SEND) | B |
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

### LEVEL, MIX and SEND (B)

**B** opens the selected module's one setting as a big slider:

- **LEVEL** for the sources (GEN, PLAY), GAIN, CLONE and PHASE;
- **MIX**, dry against wet, for the other processors.

LEFT / RIGHT change it (FUNC: ten times further). On GEN and PLAY the panel has a second row, **SEND**, the source's
send into the master REVERB; UP / DOWN move between the two. B, Enter, Back or Home close the panel.

<img src="assets/screens/attic-level-send.png" width="1024" height="768" alt="B on a GEN: its LEVEL and SEND as big sliders over the CHAIN page" loading="lazy">

### The kind picker

FUNC + UP (add) and SHIFT + hold B (replace) open the kind picker: the eighteen kinds as cards, three across, the
rows scrolling. The cross chooses one, Enter adds it or puts it in the place of the selected module, Back or Home
close the picker. The new module is drawn as the current recipe would draw it, and its route to the speakers is drawn
with it (see [ROUTING](#routing)). When replacing, choosing the kind the module already is says SAME KIND. The chain
holds six modules at most: a seventh says CHAIN FULL.

<img src="assets/screens/attic-picker.png" width="1024" height="768" alt="The kind picker over the CHAIN page: GEN, COMB, BAND, PITCH, TIME, PLAY, GAIN, HOLE and CLONE cards" loading="lazy">

## The MODULATORS page (A)

One row per modulator: its name, a trace of its last moments of output, and its destinations as chips (a module,
its number and the value it moves, with X2, X3 and so on when it moves that value on several units). The chosen
modulator's values are in the strip below. **-** and **+** sit at the top right.

- UP / DOWN (or F1 / F2) choose a modulator; past the last one are - and +.
- LEFT / RIGHT change the value chosen (FUNC: ten times further). SHIFT + LEFT / RIGHT, B or SHIFT + B choose
  another value.
- **-** removes the modulator the cursor was on last (its row is framed in red), with its wires.
- **+** opens a picker of AGITATION, PEAK and CONTROL. The new modulator's threads go into the module selected on the
  CHAIN page.
- **Hold X** draws the chosen modulator anew, its values and its threads: its old wires go, and new ones go into one
  module, on one to all of its units.
- **FUNC + hold X** here varies only the modulators and their wire depths; the modules stay as they are.
- A or Back returns to the CHAIN.

<img src="assets/screens/attic-modulators.png" width="1024" height="768" alt="The MODULATORS page: a PEAK with its trace and its destination GEN1 GAIN, and its values below" loading="lazy">

### The three kinds

| Modulator | What it makes | Its values |
| --- | --- | --- |
| AGITATION | Random steps joined by shaped ramps, bipolar | FREQ (0 to 200 Hz), AMP, EASE (smooth to jumping; negative holds, then jumps), PERIODICITY (random to strictly rising and falling), SLANT (rise against fall), JITTER (the timing of the steps), RUN, POLYADIC |
| PEAK | An envelope, struck | TRIGGER, TIME (to 60 s), SLANT, AMPLITUDE, DELAY (to 30 s), REPEATS (1 to 16, inside TIME), EASE, HOLD, CHANCE, INF REPEAT (repeats for ever: an LFO), POLYADIC |
| CONTROL | A macro with a memory | AMP (the value), DELAY (to 20 s), SMOOTH (to 60 s), SKEW (rise against fall), LOOP (echoes its past movements; at the top, for ever), RUN, POLYADIC |

**POLYADIC** is what makes ATTIC's patches swarm rather than pulse together. With it on, a modulator wired to several
destinations runs a separate copy for each: one AGITATION on the levels of six oscillators gives six different
movements, sharing only its rate and shape. With it off, every destination moves as one.

Each wire has its own depth, from -200 % to +200 %. Several wires into one value add up, and the sum is kept within
the value's range. The wires are not edited by hand: they come from the draws, and FUNC + hold X on this page draws
their depths again.

Modulation is worked out once every 64 samples, about 690 times a second. This is why a fast AGITATION (tens of Hz and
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

A popup names what was drawn: NEW PATCH and its recipe, or the module or modulator with NEW. A change made while ATTIC
plays never leaves a gap: the new patch is started a third of a second early and crossfaded in over 200 ms, at about
the loudness of the one it replaces.

### Recipes

A recipe sets the chain, how many units each module has, the ranges of their values, and which modulators wire to which
values at which depths. They are drawn the way Atelier's own factory patches are made. The recipe of the patch is named
on the chain row's strip.

| Recipe | What it draws |
| --- | --- |
| SWARM | GEN alone: many oscillators, polyadic AGITATIONs on nearly everything |
| CASCADE | GEN after GEN, the later oscillators following or ducking the earlier ones, then COMB or BAND |
| STRIKE | An impulse train or a gated GEN, at a distance through GAIN, striking COMB resonators |
| CLOUD | A few voices through PITCH's granular clouds and a tape |
| SEQUENCE | PEAKs with CHANCE and REPEATS playing gated oscillators, a tape behind them |
| TAPE | A sparse source in tape spaces |
| RESONANT SAMPLE | PLAY's heads over a sound from the card, through COMB or BAND |
| HOLE, HOLE DRONE, HOLE HITS, HOLE PAIR, HOLE SAMPLE | A sparse source, a held chord, strikes, two HOLEs in a row, or a sound, into HOLE |
| CLONE, CLONE PAIR, CLONE SAMPLE | Pulses, a moving chord or a sound into CLONE (PAIR: two CLONEs on one tempo) |
| PHASE, DIST, CRUSH, FILTER, SHIFT, FREEZE, RINGS, WARPS, XR | Material chosen for that module (chords, clusters, struck pulses), then the module, now and then a space after it |
| PHASE SAMPLE, DIST SAMPLE … XR SAMPLE | The same with a sound from the card |

A space, in these recipes, is a TIME, a HOLE or an XR closing the chain. The recipes that need a sound (RESONANT
SAMPLE and every SAMPLE recipe) are drawn only when there are HARVESTER sounds on the card.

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
- B: LEVEL and SEND.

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
spectrum as it is for as long as it is on (a PEAK wired to it catches moments), **SHIFT** moves the held spectrum in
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

Rob Jackson's AuDelay, recreated: delays of 0.2–16 s. Three echoes at golden-ratio times feed three loops, so the
rhythms never settle on a grid. **DENSITY** brings in the second and third streams and, past 75 %, lets the loops feed
each other into a grainy wash. **REGEN** is how long they last (it never runs away), **MOD** a slow chorus that builds
over the repeats, **PAN** swings each loop across, **LO-FI** goes from clean through warm to a crushed "oil can".
Moving TIME while the loops sound glides the heads like tape.

- Units: up to 4, each a whole AuDelay on a pair of channels: TIME, DENSITY, REGEN, LO-FI, MOD, PAN, MIX.
- Field: TIME across, the unit's MIX up, REGEN as the size, DENSITY as the halo.
- B: MIX (ATTIC's, over the whole module).

XR is limited to four units because each holds 48 s of delay memory, about 17 MB.

## The master REVERB

One reverb serves the whole ATTIC (the TRACKER's TAL reverb, with GRANOLA's settings). The sources feed it through
their **SEND** (B on GEN or PLAY); the processors have no send. A source's send is taken after its routing, so the
reverb comes back from the speakers the sound went to. After STOP the reverb rings on until its tail is gone.

Its controls are on the SETTINGS page's **REVERB** tab: DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL, 0 to 100 %.
UP / DOWN choose one, LEFT / RIGHT change it (SHIFT or FUNC: by ten). The reverb is saved with the session and held in
every snapshot.

<img src="assets/screens/attic-settings-reverb.png" width="1024" height="768" alt="SETTINGS, REVERB tab: DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL" loading="lazy">

## SETTINGS (FUNC + Bank)

FUNC + Bank, or Enter on the SESSIONS page, opens SETTINGS. F1 / F2 change the tab: **SESSION**, **REVERB** and, with
an OUTBOX 8 connected, **OUTBOX**. UP / DOWN choose a field, LEFT / RIGHT change it (SHIFT or FUNC: ten times further).
Enter returns to the CHAIN.

| Field | What it does |
| --- | --- |
| MORPH | How long a snapshot takes to glide in, 0 to 60 s (1 s to begin with) |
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

### The OUTBOX tab

With an Elektron OUTBOX 8 connected, ATTIC plays a channel for each of its outputs that has a speaker, and the jack
still gets everything folded to stereo. On the OUTBOX tab, UP / DOWN choose an output and RIGHT / LEFT say whether a
speaker is on it; at least one stays on. Each output shows the channel it plays and its level. How to connect the
OUTBOX 8 is in [GRANOLA](granola.html).

<img src="assets/screens/attic-settings-outbox.png" width="1024" height="768" alt="SETTINGS, OUTBOX tab: eight outputs, three of them with speakers playing channels 1 to 3" loading="lazy">

## Playing

**Play** starts and stops ATTIC. Stopping lets the tails ring: the sound falls 60 dB over four seconds, and the reverb
rings out after it. ATTIC's output ends in a limiter at -1 dBFS.

**SHIFT + A** arms and disarms the STUDIO recorder, as in the other appliances.

## Snapshots and sessions

**Bank: SNAPSHOTS** (32, eight a row). Hold stores, tap (or Enter) recalls. A snapshot is the whole machine: the chain,
the modulators and wires, the recipe, OUTPUT, MORPH, ROUTING, the master REVERB, and whether ATTIC was playing, so
recalling it also starts or stops ATTIC as it was. A snapshot of the same shape as the patch playing (the same modules, modulators and number of wires) glides to its
values over MORPH; any other is crossfaded in. A stored tile shows its chain as coloured bars and its modulators as
dots, and a bar along its foot if it was stored playing.

**SHIFT + Bank: SESSIONS** (64). Tap loads, hold saves; the + above the slots gives a new session, drawn from any
recipe and stopped. Enter opens SETTINGS. A session holds the patch, its settings and its 32 snapshots, in
`attic-session-slots/slot-NN.attic`.

**Undo and redo** work as everywhere (SHIFT, then FUNC held; F1 undoes, F2 redoes): every draw, value, unit, module,
snapshot stored or recalled is a step.

To leave, hold FUNC, then SHIFT: EXIT ATTIC? and then SAVE BEFORE EXIT?, as in every appliance. The installer asks
whether to install ATTIC.

## CPU

Every module costs a measured share of the Brick's processor, per unit and per channel. Every draw (a new patch, a
variation, hold X, a module added or replaced) is kept within about half of the Brick's audio time, counted at eight
channels whether an OUTBOX 8 is connected or not, with the master REVERB's share taken off first. Where a draw would
go over, units are switched off until it fits.

Units you add yourself (FUNC + RIGHT, or Enter on a unit that is off) are not checked against that budget. A module
filled by hand can ask for more than the Brick has, and the sound will then break up: take a few units off, or bypass
a module, to bring it back.

The heaviest modules for their size are FREEZE (an FFT analysis and resynthesis on every channel), RINGS in MODAL with
many MODES, WARPS (four times oversampled), XR and CLONE. GEN, TIME and the filters are cheap per unit.

## On the Brick Pro

The Brick Pro's left stick is a DJ filter: turned like a knob, counter-clockwise is a low pass and clockwise a band
pass, then a high pass. Unlocked, it filters the whole of ATTIC. Clicking the left stick locks it to the module chosen. A source has only the sound it adds filtered; a processor has everything that leaves it filtered. Click again to
unlock; leaving ATTIC unlocks it too. The [manual](manual.html#the-dj-filter) has the details.
