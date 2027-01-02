# VAULT

VAULT holds classic synthesizers, recreated, and one of our own. Each session is one of them, played over MIDI from a hardware sequencer or
keyboard, or by VAULT's own sequence generator. There are seventeen on its shelf:

| Synthesizer | What it is | Voices | Recipes |
| --- | --- | --- | --- |
| [CS-80](#cs-80) | Yamaha, 1977 | 8 | 309 |
| [ARP 2600](#arp-2600) | ARP, 1971, with its patch cables | 1 | 258 |
| [BIOFIELD](#biofield) | Wavetables, two filters and modulation matrix | 16 | 484 |
| [SYNCLAVIER](#synclavier) | New England Digital, 1980 | 32 | 252 |
| [WAVESTATION](#wavestation) | Korg, 1991: vectors and wave sequences. **Needs ROMs you supply** | 32 | 189 |
| [VIRUS C](#virus-c) | Access, 2002. **Needs a ROM you supply, a free download from its maker** | 32 | 606 |
| [FS1R](#fs1r) | Yamaha, 1998: formants and FM | 16 | 594 |
| [K5000](#k5000) | Kawai, 1996: additive | 32 | 595 |
| [VCS3](#vcs3) | EMS, 1969, with its pin matrix | 1 | 277 |
| [PLIANT](#pliant) | A body of springs read at the pitch of the key, with a pin matrix | 4 | 214 |
| [FIZMO](#fizmo) | Ensoniq, 1998: transwaves. **Needs a free update from its maker and a wave ROM you supply** | 48 | 228 |
| [JD-990](#jd-990) | Roland, 1993: four tones of sampled waves. **Needs ROMs you supply** | 24 | 226 |
| [ACXEL](#acxel) | Technos, 1987: additive, takes your samples apart | 8 | 285 |
| [GENDYN](#gendyn) | After Iannis Xenakis's stochastic synthesis, 1991 | 8 | 224 |
| [LUNA](#luna) | Neutral Labs, 2026: logic gates and square oscillators, with patch cables | 1 | 109 |
| [STEAMPIPE](#steampipe) | Erica Synths, 2024: steam blown into a pipe | 8 | 138 |
| [MASK1](#mask1) | Kodamo, 2022: one sine read through a mask of nine bits | 12 | 298 |

CS-80, ARP 2600 and VCS3 follow figures in makers' manuals and schematics. PLIANT is our own design. ACXEL is built from published descriptions and recordings, and GENDYN from published descriptions. SYNCLAVIER follows source code New England Digital's heirs
published. Part of BIOFIELD's DSP is translated from an existing instrument's. WAVESTATION, VIRUS C, FS1R, K5000, FIZMO, JD-990 and MASK1 run or translate the makers' own programs, as far as those go, and each
section says what is genuine and what is inferred. Each panel is laid out as on the instrument, on black.

<img src="assets/screens/vault-panel.png" width="1024" height="768" alt="CS-80's panel: levers of VCO, VCF and VCA in two rows, sub oscillator, feet and tone selector below" loading="lazy">

## First sound

1. Open VAULT, on the home screen's third page. The shelf shows its synthesizers: left / right choose, **Enter** takes one.
2. Press **Play**. It arrives with a recipe and a sequence already drawn.
3. Hold **SHIFT + X** for a new tone, or **SHIFT + B** for a new sequence.
4. Press **SHIFT + Y** to go through recipes by family.
5. **FUNC + F1** takes back the last thing done, up to thirty steps.

To play it from a sequencer, see [MIDI](#midi).

<img src="assets/screens/vault-shelf.png" width="1024" height="768" alt="VAULT's shelf: MASK1, twelve voices" loading="lazy">

## Panel

The panel is wider than the screen and scrolls with the control chosen. Top line shows the recipe, the control and its value.
Performance levers rest at the top and are pulled down for more, as on the instrument.

| To | Do this |
| --- | --- |
| Next control | Left / right |
| Move it (faster when held) | Up / down |
| Next place of a switch | Enter |
| Take a cable in hand, on a jack of ARP 2600 or LUNA | Enter (see [patch cables](#patch-cables)) |
| Next section | SHIFT + left / right, or F1 / F2 |
| Row above or below | FUNC + up / down |
| Shift octave, three either way | SHIFT + up / down |
| Play or stop the sequence | Play |
| Recipes | SHIFT + Y |
| LIFEBLOOD over the synthesizer | Y |
| Another CC for this control | A, then move a knob on your controller |
| Let go of that CC | FUNC + A |
| SETTINGS | B |
| SNAPSHOTS, SESSIONS | Bank, SHIFT + Bank |
| Undo, redo | FUNC + F1, FUNC + F2 |

The octave moves everything it plays from the next note on, over MIDI and from the sequence.

## Draws

| Hold | It draws |
| --- | --- |
| X | This control (tap), or its whole section (hold) |
| SHIFT + X | New tone |
| FUNC + X | Variation of what you hear |
| SHIFT + B | New sequence: pitch, rhythm and modulation |

A new tone starts from a recipe and crosses its rows, oscillators, filters, envelopes, ring modulator and sub oscillator with
those of others, then moves them. VAULT listens to the result, sets VOLUME so that it is as loud as the recipe it began
from, and makes it again if it comes out silent. The tone is named by its family and a number, such as BRASS 4821.

LEVEL, REVERB, DELAY, foot switches and MIDI settings are yours: no draw moves them.

## Recipes

CS-80 has 309 recipes in eighteen families, from brass, strings, keys and basses to drum sounds, drones and effects. ARP 2600 has 258
of its own in seventeen, BIOFIELD 484 in eighteen, SYNCLAVIER 252 in fourteen, WAVESTATION 189 in twelve, VIRUS C 606 in nine, FS1R 594 in twenty,
K5000 595 in fourteen, VCS3 277 in seventeen, PLIANT 214 in seventeen, FIZMO 228 in eight, JD-990 226 in eight, ACXEL 285 in sixteen, GENDYN 224 in fourteen, LUNA 109 in nine, STEAMPIPE 138 in fifteen and MASK1 298 in eleven. SHIFT + Y opens them:

- Left / right, or F1 / F2, change the family. Up / down choose the recipe, five at a time with SHIFT.
- Each is heard as you reach it, with **Play** on or over MIDI.
- **Enter** takes it. **Back** leaves the sound as it was. FUNC + hold X takes it varied.

<img src="assets/screens/vault-recipes.png" width="1024" height="768" alt="RECIPES: families on the left with how many each has, recipes of ORGANS on the right" loading="lazy">

CS-80's twenty-two factory tones are on its panel, on TONE SELECTOR.

## Sequence generator

SETTINGS (B) has a SEQ tab with three sides: PITCH, RHYTHM and MODULATION. Left / right on the top line, or SHIFT + F1 / F2,
go from one to the next. Each has a die: **Enter** on it, or X, draws that side and leaves the other two.

**PITCH**

| Setting | What it is |
| --- | --- |
| SCOPE | What it writes: LEAD, BASSLINE, CHORDS, ARPEGGIO, OSTINATO, PERCUSSION, DRONE or TWO HANDS. ANY picks one that suits the recipe, and PHRASE is the recipe's own phrase |
| LINE | How notes are made, 63 ways in all (ACID, WALKING, CALL, RUNS...) |
| HARMONY, CHANGE | Progression, and how long each chord stands. FREE is a progression of the sequence's own |
| KEY, SCALE | Root note and scale it stays in |
| OCTAVE, RANGE | Where it lies, and how far it reaches |
| CYCLES | What changes as it goes round: a note or two DRIFTS, its end ANSWERS, the line MOVES by degrees, leaps OCTAVES, TURNS or MIRRORS. LEARNS finds another way through the same line, from which note usually follows which in it; first and last notes stay. FREE is any of these |
| VARIATION, EVERY | How much changes, and every how many cycles |

After eight variations it comes back to where it started.

A drawn sequence stays in its register: RANGE is one octave, a note or two change or its end does, and chords move slowly. One draw in eight travels further, with a wider RANGE
and any of CYCLES. You can set all of it by hand. Sequences saved before build 274 play as they did.

<img src="assets/screens/vault-pitch.png" width="1024" height="768" alt="SEQ tab, PITCH side: die, notes of the cycle heard, and eleven settings with KEY and SCALE" loading="lazy">

**RHYTHM** has TEMPO, RHYTHM (67 of them), LENGTH (1 to 64 steps), CLOCK (1/2 to 1/32, with triplets), DENSITY, SWING, GATE, ACCENT,
and its own VARIATION and EVERY. A rhythm's name says how dense a bar is and where it leans. The bar itself is drawn,
so the same name gives different bars. Notes get louder and softer smoothly through eight cycles, and ACCENT sets how far. At 50% DENSITY the bar is as drawn; below it the weakest notes go first.

**MODULATION** moves controls of the panel. It is off in a new sequence: TARGETS says how many, from none to
all of them. MOTION is how they move (STEPS, GLIDES,
WAVES, RAMPS, PULSES, BLOCKS or MIXED), with DEPTH, PACE and SMOOTH. They move around the values on the panel and never change them, so
Stop gives the panel back as you set it. VOLUME, PITCH and the foot switches are never targets.

<img src="assets/screens/vault-modulation.png" width="1024" height="768" alt="SEQ tab, MODULATION side: 24 targets, each with its name and where it stands" loading="lazy">

## MIDI

Connect by Bluetooth or by USB:

- **Bluetooth:** [SETTINGS > BLUETOOTH](manual.html#bluetooth-midi) on the home screen, MIDI side. Press Enter on SEARCH, then on your
  device.
- **USB:** switch on USB in VAULT's SETTINGS, MIDI. The Brick then hosts what is plugged into its port.

We have played it from an OXI One over Bluetooth. USB has not been tried with a real sequencer yet. A sequencer with DIN sockets
alone, such as SEQ12, needs a USB MIDI interface or a Bluetooth MIDI adapter.

| MIDI tab | What it is |
| --- | --- |
| CHANNEL | ALL, or 1 to 16. With ALL, pitch bend and pressure of a channel reach that channel's notes alone |
| BEND | Pitch bend range |
| PRESSURE | Where channel pressure goes: ALL NOTES, LAST NOTE or EACH NOTE ONLY. Polyphonic pressure always reaches its note |
| TOUCH CC | CC that works as touch, for sequencers without aftertouch |
| PROGRAM | What a program change recalls: snapshots, recipes or nothing |
| MPE | Channel 1 is master, 2 to 16 a note each |
| PICKUP | A knob takes hold once it passes where the control stands |
| KEEP | Keeps this setup for new sessions |

SCALE and ROOT, in SETTINGS, SETUP, hold incoming notes to a key, nearest note first. They are OFF to begin with.

Each control has a CC from the start and an NRPN of fourteen bits. ARP 2600's jacks have their NRPN, and a CC once you give
them one with A. The CC tab lists controls from A to Z, and SHIFT + up / down go to the next letter. Charts of
[CS-80](app/docs/VAULT.md#chart), [ARP 2600](app/docs/VAULT.md#chart-1), [BIOFIELD](app/docs/VAULT.md#chart-2),
[SYNCLAVIER](app/docs/VAULT.md#chart-3) and [WAVESTATION](app/docs/WAVESTATION.md#chart) have all of them. For OXI One there are
instrument definitions: [CS-80](app/docs/reference/VAULT-CS-80.oxiindef), [ARP 2600](app/docs/reference/VAULT-ARP-2600.oxiindef),
[BIOFIELD](app/docs/reference/VAULT-BIOFIELD.oxiindef), [SYNCLAVIER](app/docs/reference/VAULT-SYNCLAVIER.oxiindef),
[WAVESTATION](app/docs/reference/VAULT-WAVESTATION.oxiindef),
[VIRUS C](app/docs/reference/VAULT-VIRUS.oxiindef),
[FS1R](app/docs/reference/VAULT-FS1R.oxiindef),
[K5000](app/docs/reference/VAULT-K5000.oxiindef),
[VCS3](app/docs/reference/VAULT-VCS3.oxiindef),
[PLIANT](app/docs/reference/VAULT-PLIANT.oxiindef). FIZMO, JD-990, ACXEL, GENDYN, LUNA, STEAMPIPE and MASK1 have none yet; the CC tab lists their controls.

While MIDI comes in, the Brick does not power off by itself.

## CS-80

Eight notes, two channels each. A channel has sawtooth, pulse with its own width modulation, and noise, then high-pass and low-pass
filters, a sine added after them, and an amplifier. After all of them come ring modulator and tremolo or chorus.

As on the instrument, a ninth key is silent until one is let go. Touch opens both filter and level, by how hard a key is struck
and by pressure after it, so a sequencer that sends velocity and pressure gets more out of it.

We worked from the owner's and service manuals, adjustment procedure and schematics, not from an instrument. Some values aren't
in those documents, such as depth of vibrato and how the filters distort, and we set them by inference.
[VAULT's technical page](app/docs/VAULT.md#cs-80) lists which are documented and which are not.

## ARP 2600

One voice: three oscillators, noise and ring modulator into a filter and an amplifier, with two envelopes, sample & hold, voltage
processors, envelope follower and spring reverb. UPPER VOICE, an output of the keyboard, gives a second note to whatever it is plugged
into.

<img src="assets/screens/vault-arp2600.png" width="1024" height="768" alt="ARP 2600's panel: three VCOs and filter above, keyboard, noise and voltage processors below, one yellow cable" loading="lazy">

The panel follows ARP's drawing, on black: 124 controls in sixteen sections, forty-nine of them jacks. The keyboard's controls are where the
left speaker was.

### Patch cables

It makes sound with no cable in it, because it is wired behind the panel. The box under each jack says what arrives there. A cable
takes the place of that wire. Any of thirty-seven outputs goes to any jack, sound and control alike, and one output can feed as many
jacks as you like.

| On a jack | It does |
| --- | --- |
| Enter | Takes a cable in hand. Left / right, up / down carry it from output to output, Enter plugs it in, Back puts it down |
| Enter on the output already there | Pulls it out, and the wire behind the panel is back |
| Up / down | Next output, without the trip |
| X | Draws a cable |

Cables have the colour of the module they come from. OPEN is a plug with nothing on its other end, which silences the
wire. Recipes, draws, snapshots and sessions hold cables like any other control.

<img src="assets/screens/vault-cable.png" width="1024" height="768" alt="A cable in hand: from VCO 2's sine to VCO 3's third FM input" loading="lazy">

### How it behaves

- It runs at twice the sample rate, so an oscillator can bend another, or the filter, at the speed of sound. A patch may feed
  itself.
- Both of ARP's filters are there, on a switch: 4012 and the later 4072. From about half of RESONANCE on they sing, and then follow the
  keys.
- A VCO switched to L F leaves the keyboard and goes from 0.03 to 30 Hz.
- Patches that play by themselves do so while a key is down or **Play** is on.
- Velocity and pressure are outputs too. VEL F and VEL A send velocity to filter and amplifier. The original has neither, nor KEY
  PRIORITY or the OPEN plug.
- It has no oscillator sync, because the original has none.

We worked from the owner's manual, service manual, schematics and patent, not from an instrument. How filters and amplifier begin to bend,
curves of the envelopes and size of the springs are inferred.
[VAULT's technical page](app/docs/VAULT.md#arp-2600) lists them.

<img src="assets/screens/vault-arp2600-recipes.png" width="1024" height="768" alt="RECIPES of ARP 2600: RING MODULATION chosen, a small panel with its cables beside each name" loading="lazy">

## BIOFIELD

Sixteen voices. Each has three oscillators with wavetables, two filters, four envelopes and three LFOs, joined by a matrix of
sixteen modulations. Two effects follow. Part of its DSP is translated from an existing instrument's.

<img src="assets/screens/vault-biofield.png" width="1024" height="768" alt="BIOFIELD: display with the curve of filter 1, matrix of parameters on the right, four dials under it" loading="lazy">

A control is either in the matrix on the right, on the dial under its column, or on a page of the display, on one of the two dials under it.
Left / right go through all of them. The display draws what you turn: a wave in its table, a filter's curve, an envelope, an LFO.

- **FUNC + up / down** go to the same control of the next oscillator, filter, envelope, LFO or matrix slot.
- Up / down move one step of the display, 0 to 127 or -64 to +63.
- Lamps under the logo are voices.
- There are 119 wavetables. 68 of them are made by formula.
- 484 recipes in eighteen families: basses, leads, pads, sweeps, atmospheres, stabs, sequences, percussion and effects. None has delay or
  reverb, because Amalthea has its own.
- It has no samples and no arpeggiator. VAULT's sequence generator plays instead.

Its reverb is also the master REVERB of every appliance that has one, since build 250.

## SYNCLAVIER

Digital synthesis by partial timbres. A sound is up to four of them, and each has a wave of 24 harmonics, a modulator (FM), and two
envelopes: one for volume, one for how deep the modulator goes. There is no filter. Glass and metal come from ratios that aren't whole
numbers, and from harmonic envelopes that fall faster than the volume.

<img src="assets/screens/vault-synclavier.png" width="1024" height="768" alt="SYNCLAVIER: red display, two envelopes, rows of buttons and 24 harmonics as bars" loading="lazy">

- Four PARTIAL SELECT buttons are lit where a partial sounds. **Enter** on a knob goes to the same control of the next partial.
- **TIMBRE FRAMES** are up to eight waves in turn, each spliced into the next while the note lasts.
- 237 controls, 32 voices, and 252 recipes in fourteen families: bells, glass, gongs, plates, frozen things, pads, keys,
  basses, leads and drones.

Pitches, tables, envelopes and steps come from New England Digital's source, published in 2017. We haven't compared it with a real
instrument. Early versions kept the coarse 8-bit steps of its voice card and hissed around every note, so waves, FM and envelopes are smooth
here. [VAULT's technical page](app/docs/VAULT.md#synclavier) says what is documented, inferred and guessed.

## WAVESTATION

> **You need to supply Korg's ROMs.** Amalthea doesn't contain them. Until they are on the SD card, Wavestation is silent and its panel says
> what is missing.

Copy images of your own to `AMALTHEA/WAVESTATION/` on the SD card, six files in all:

| ROMs | Files | Size of each |
| --- | --- | --- |
| Program of the A/D, version 1.25 | Two | 131072 bytes |
| Waves of the EX and A/D: WS3P7, WS3P8, WS3P9 and WS4P0 | Four | 524288 bytes |

File names don't matter, because VAULT recognises them by content. Then open Wavestation. There is nothing to convert, and other versions of the program
don't work.

It is Korg's Wavestation A/D, of 1991: vector synthesis and wave sequences. 240 controls, 32 voices, and 189 recipes in twelve families.

<img src="assets/screens/vault-wavestation.png" width="1024" height="768" alt="WAVESTATION: display, waves and envelopes as pictures, rows of parameters below, buttons A, B, C, D and PATCH" loading="lazy">

- **Four waves,** A, B, C and D, stand at the points of a diamond. MIX ENVELOPE walks between them, and VECTOR STICK moves a note from
  there while it sounds.
- **Wave sequences** play up to sixteen waves in turn, each fading into the next. WAVES, TUNING, RHYTHM and DICE write the steps.
- **Effects:** 44 of them, two at a time. They are part of the recipe, as on the instrument.
- The panel has five faces, A, B, C, D and PATCH. **Enter** on a knob goes to the same control of the next wave.

Korg's own program runs here as it is, on an interpreter of its processor, so envelopes, vector, sequences and modulation are decided by it. The three sound
chips under it are made again, at the instrument's 31.25 kHz.

The filter's scale and the exciter's shape are inferred. We never compared it with a real Wavestation. Waves 32 to 396 of the first model aren't
there, apart from those the A/D has again, and neither are distortion, compressor and vocoder effects.
[Its technical page](app/docs/WAVESTATION.md) has the rest.

## VIRUS C

> **You need to supply Access's ROM.** Amalthea doesn't contain it. It is inside a free operating system update from the maker. Until it is on the SD
> card, Virus C is silent and its panel says what is missing.

1. Go to [www.virus.info/downloads](https://www.virus.info/downloads), Operating Systems. The site asks for a free login.
2. Download the update for Virus C, **OS 6.5 (build x352)**, and unzip it.
3. Take `first_c_650x352.mid` from its OS folder.
4. Copy it to `AMALTHEA/VIRUS/` on the SD card.
5. Open Virus C in VAULT.

There is nothing to convert. Other versions don't work.

It is Access's Virus C, of 2002. 164 controls, 32 voices, and 606 recipes in nine families.

<img src="assets/screens/vault-virus.png" width="1024" height="768" alt="VIRUS C: red display with the curve of a filter, seven rows of knobs, lamps showing which unit each row has" loading="lazy">

- The panel has seven rows. Rows of oscillators, LFOs and effects show one unit at a time, and lamps say which. **Enter** on a knob goes to the next unit.
- The display draws what you turn: wave, filters, envelope or LFO.
- It has no delay, reverb or arpeggiator, because Amalthea has its own effects and VAULT has a sequence generator. Vocoder and multi mode are
  not there either.

Its synthesis program is translated instruction by instruction. We ran the translation against the original program with 1536 sounds, and all of them came out
identical. We never compared it with a real Virus C, and its converters and output stage aren't modelled.
[Its technical page](app/docs/VIRUS-C.md) has the rest.

## FS1R

Yamaha's FS1R, of 1998: formant synthesis and FM. 690 controls, 16 voices, and 594 recipes in twenty families. It needs no file.

<img src="assets/screens/vault-fs1r.png" width="1024" height="768" alt="FS1R: formant sequence drawn as lines, algorithm, and rows of parameters; buttons for eight voiced and eight unvoiced operators" loading="lazy">

- A note has eight voiced operators and eight unvoiced ones, which are bands of noise, joined by one of 88 algorithms.
- **Ninety formant sequences,** recorded speech and rhythm, move the operators. RUNS plays one at any speed, with a loop. SCRATCH stops it, and you go
  through its words by hand. Recipes named BY HAND start that way.
- F1 / F2 go through PLAY, VOICE, FILTER and a face for each operator. **Enter** goes to the same control of the next operator.
- Its own effects aren't there, and a recipe is one part, not four in layers.

What the instrument's processor does, such as scaling, envelope times and running sequences, follows its own program, and formant sequences and
algorithms are the instrument's own. The two sound chips are another matter: nobody has their insides, so they are modelled from recordings. That work was done by
[FSVR](https://github.com/Bronislavus/FSVR) (GPL-3), from which this engine is transcribed. We never compared it with a real FS1R.
[Its technical page](app/docs/FS1R.md) has the rest.

## K5000

Kawai's K5000, of 1996: additive synthesis. 32 voices, and 595 recipes in fourteen families. It needs no file.

<img src="assets/screens/vault-k5000.png" width="1024" height="768" alt="K5000: harmonics of three sources as coloured bars, VOLUME and twelve knobs below" loading="lazy">

- A sound has up to six sources of 64 harmonics each. Every harmonic has its own envelope, and velocity goes from a soft spectrum to a loud one.
- A **formant filter** of 128 bands can move over them.
- Harmonics and formant filter are pictures: take hold of a group and move it.
- F1 / F2 go through PLAY, HARMONICS, FORMANT, FILTER + AMP and SOURCE. **Enter** goes to the same control of the next source.
- Each source takes a voice, so a recipe with six leaves five notes.

Kawai's own voice program is translated, and in 842 calls out of 842 it gave the same result as the original. The sound chips are inferred from documents,
patches and recordings, and no whole patch was matched against a recording. PCM waves aren't there, because nobody has published them, so recipes use
none. Its effects and equaliser aren't there either.
[Its technical page](app/docs/K5000.md) says what is certain and what is not.

## VCS3

EMS's VCS3, of 1969: three oscillators, noise, ring modulator, diode ladder filter, envelope shaper, spring reverb and joystick, joined by a matrix of 256
holes. One voice, and 277 recipes in seventeen families. It needs no file.

<img src="assets/screens/vault-vcs3.png" width="1024" height="768" alt="VCS3's upright panel: oscillators, noise, ring modulator, filter, envelope shaper and reverb" loading="lazy">

It has two pages, one above the other, as on the instrument: modules on the first, then matrix, joystick, output levels and keyboard on the second. The page
follows your hand, and **FUNC + down** from the lowest row goes to the matrix.

<img src="assets/screens/vault-vcs3-matrix.png" width="1024" height="768" alt="VCS3's lying panel: matrix of sixteen by sixteen with its pins, joystick and output levels" loading="lazy">

| On the matrix | It does |
| --- | --- |
| Left / right, up / down | Go from hole to hole. Signals have white names, controls amber ones |
| Enter | Puts a pin in: white, then red, then green, then out again |
| X | Draws a pin. Hold draws the whole matrix |

- **Pins are resistors.** Two in a row load their source, two in a column share it, and a green one lets about a sixth of a white one through.
- **Anything can feed anything,** itself included. One pin can also take all sound away; draws are listened to, and made again when they come out next to silent.
- The envelope shaper goes round by itself when OFF is low, so many patches play for as long as a key is down.
- Oscillators and filter can follow the keyboard directly. The original needs a pin for that.

We worked from EMS's manuals and circuit drawings, not from an instrument. How the filter bends when driven, values of some pins and colour of the springs are
inferred. [Its technical page](app/docs/VCS3.md) lists them.

## PLIANT

Our own synthesizer, on the chassis of VCS3. A key strikes a body of 128 masses joined by springs. It swings slowly, and three readers go round it once for
each cycle of the note, so what they pass is the waveform. Timbre is therefore the shape the body has at that moment, while pitch stays exact. Four voices share one body, so a new
key strikes what the last one left moving. 214 recipes in seventeen families. It needs no file.

<img src="assets/screens/vault-pliant.png" width="1024" height="768" alt="PLIANT's first page: three readers, body drawn as it moves, strike and noise" loading="lazy">

Readers, body and strike are on the first page, matrix on the second, envelope, filter, SHIVER (short modulated delay), SMEAR (diffuse tail) and outputs on the third.

<img src="assets/screens/vault-pliant-matrix.png" width="1024" height="768" alt="PLIANT's matrix: pins of several colours and sizes, settings of one of them on the right" loading="lazy">

**Enter** on an empty hole puts a pin in. Enter again opens its settings:

| Setting | What it is |
| --- | --- |
| MADE OF | WIRE passes everything, DIODE half of the wave, FOLD bends loud parts back, DELAY holds it for up to 90 ms, TIMES multiplies it by another row. NONE takes the pin out |
| A, B | Its depth, either way, on each of two matrices. The stick on the panel goes from A to B |
| TIME | Length of a DELAY. For others, a lag of up to half a second |
| BY | Row that opens and closes the pin |
| RHYTHM | Pattern of sixteenths in which the pin is there, at session tempo |

The matrix can push the body with anything, sound included, and bring back how it stands. SHIVER and SMEAR are on the matrix too, so their output can move the
body. [Its technical page](app/docs/PLIANT.md) has the rest.

## FIZMO

> **You need to supply two files.** Amalthea contains neither. One is a free update from Ensoniq, the other is the wave ROM of a real instrument, which
> nobody has published. Without both, FIZMO is silent and its panel says so.

Both go to `AMALTHEA/FIZMO/` on the SD card:

| File | Size | Where it comes from |
| --- | --- | --- |
| System, OS 1.10 | 877198 bytes | Ensoniq published it as a free update. Download [Ensoniq FIZMO OS v1.10 flash update](https://dbwbp.com/synthbin/Ensoniq%20FIZMO%20OS%20v1.10%20flash%20update.zip), unzip it and copy the .mid file |
| Wave ROM | 4194304 bytes | A dump of your own instrument, in either byte order. The update doesn't contain it |

File names don't matter, because VAULT recognises files by content. There is nothing to convert. Other versions of the system don't work.

It is Ensoniq's Fizmo, of 1998: transwaves, which are waves of many frames that a note moves through while it sounds. 934 controls, 48 voices, and 228 recipes in
eight families.

<img src="assets/screens/vault-fizmo.png" width="1024" height="768" alt="FIZMO: red display, waves of oscillators drawn frame behind frame, five large knobs F, I, Z, M and O" loading="lazy">

- A recipe has up to **four sounds of two oscillators**. Each oscillator has its own wave, filter, three envelopes and LFO.
- The panel has PLAY, with knobs F, I, Z, M and O, EFFECT and REVERB, then four faces for an oscillator: WAVE, FILTER, ENVELOPES and LFO + KEYS.
  **Enter** on an oscillator's control goes to the same control of the next one.
- **Effects:** 41 of them, one at a time, then a reverb. They are part of the recipe, as on the instrument. EFFECT MIX and REVERB MIX at 0 leave it dry. Another
  effect takes a third of a second to load.
- It has no arpeggiator, because VAULT has a sequence generator. The VOCODER effect has no input, so it does little.

Ensoniq's own system runs here as it is, on an interpreter of its processor, so envelopes, LFOs, modulation and movement through waves are decided by it. Its effects are
translated from the system's own programs. The two sound chips are made again, at the instrument's 44.1 kHz. Processor and chips are ported from Gizmo by Zerosize Audio
(MIT).

The resonant filters are inferred, because their chip has no public specification. That is the largest open question about its tone. We never had a genuine wave ROM
either, so FIZMO has not been tried with one.
[Its technical page](app/docs/FIZMO.md) has the rest.

## JD-990

> **You need to supply four ROMs.** They aren't in Amalthea, but they can be obtained: dumps of these chips exist, or you can read them from your own JD-990.
> Until all four are on the SD card, JD-990 is silent and its panel says so.

Copy the four to `AMALTHEA/JD990/` on the SD card:

| ROM | Chip | Bytes | sha256 |
| --- | --- | --- | --- |
| System, version 1.05 | IC31 | 524288 | `7a1a1c4363e526f02e75a633b1ae389a7ea2753fe93d0e86e655997184bcc1b2` |
| Waves A | IC15 | 2097152 | `f2e6df9ee12ba1613ef54260063c34bc75f4cbf85874202dcd6899d31b3f6cff` |
| Waves B | IC14 | 2097152 | `14289797c57e9b33aa17e33b484a2a2ce0a1f7054f7a324b53f14d443530c259` |
| Waves C | IC13 | 2097152 | `15997168126e943a73a83a88600e21aff37d3fd77bc0294bc2c115bc221ffdb0` |

Sizes and sha256 let you check that what you have is the right version. Amalthea recognises files by content, so names don't matter. The system may be in either byte order, and its
sha256 then differs from the one above if bytes are swapped. There is nothing to convert, and other versions don't work.

It is Roland's JD-990, of 1993: four tones to a patch, each a sampled wave with its own filter, envelopes and LFOs. 459 controls, 24 voices, and 226 recipes in eight families.

<img src="assets/screens/vault-jd990.png" width="1024" height="768" alt="JD-990: blue display, buttons of faces and tones above, filter of tone A with its curve and envelope below" loading="lazy">

- **Structures** join tones in pairs: added, ring modulated, or one bending the other (FXM).
- The panel has eight faces: PLAY, FX A, FX B, WAVE, FILTER, LEVEL, LFO and CONTROL. The last five show one tone at a time, and **Enter** on a control goes to the same
  one of the next tone.
- **Effects:** distortion, phaser, spectrum and enhancer in FX A, chorus, delay and reverb in FX B. They are part of the recipe, as on the instrument, and all can be switched
  off.
- There are 195 waves. The last 88 are instruments, drums and loops: choose them by hand, because draws never bring them in.
- A control being turned moves about twelve times a second, and a new patch takes 160 ms. That is the instrument's own pace.
- Rhythm sets, performances, songs, expansion boards and cards aren't there.

Roland's own system runs here as it is, on an interpreter of its processor, apart from one fault we mended: envelopes slowed to half speed when a control was turned over MIDI. Sample
player, filters and effects chips are made again, at the instrument's 44.1 kHz. Processor and chips are ported from sound-carcass by Ian Karlsson (BSD).

A second processor inside the first has a program nobody has read out. It hands out steps of LFOs and envelopes, and what it does is inferred from what the system expects of it. How
the custom chips work inside is inferred too. We compared it with recordings of a real JD-990's demo songs, where tone agrees within about 0.5 dB between 200 Hz and 8 kHz, and never with
an instrument in hand.
[Its technical page](app/docs/JD-990.md) has the rest.

## ACXEL

Technos Acxel was made in Quebec in 1987, in small numbers. It is an additive synthesizer that takes a sample apart and plays what it found with many small oscillators, its cells. 285 recipes in
sixteen families. It needs no file.

<img src="assets/screens/vault-acxel.png" width="1024" height="768" alt="ACXEL: AMP of each cell drawn on 64 by 32 red lights, display with the recipe below" loading="lazy">

Its **Grapher** is the page: 64 by 32 red lights on which you draw levels, waves and envelopes. F1 / F2 go through seventeen displays: SOUND, CELLS, AMP, INT, BEAT, PHASE, WAVE, DRAWN WAVE, CELL VOLUME,
CELL PITCH, VOL, FILTER, FM, COLOR, LFO 1, LFO 2 and PLAY.

| To | Do this |
| --- | --- |
| Next column of lights, or next key | Left / right |
| Draw: light up or down, or a key's value | Up / down |
| From keys above to lights, to keys below | FUNC + up / down |
| Next curve of this display: soft, hard, next group of cells | Enter in the lights |
| List samples on the card | Enter on SOUND A or SOUND B |

An envelope has two shapes, soft and hard, and how hard you strike goes between them. Shape in hand is bright, the other dim behind it.

### Samples of your own

Enter on SOUND A or SOUND B lists folders and samples on the SD card. Enter on one takes it apart while the music goes on. Up to 128 cells then play it at any pitch, and it keeps its length.

- It uses the first 4.2 seconds after any silence. Files can be up to 96 MB.
- One melody note, one voice or one struck object gives most. A dense mix becomes something else.
- What was found is kept in snapshots and sessions, so the sample isn't needed again.
- Recipes and draws leave it where it is.

### Beyond the original

| Key | What it does |
| --- | --- |
| MORPH | Goes between SOUND A and SOUND B: cells SWAP one by one, SWEEP over, DRIFT, or GRAFT pitches of one onto levels of the other |
| BREED | Cells take on what their neighbours do |
| DIRECTION, PLACE | Sound runs FORWARD, BACKWARD, PENDULUM or SCRAMBLE, or stands STILL at one place |
| TUNING, PULL | Pulls cells onto harmonics, or onto notes of the key |
| STRETCH, TILT, STAGGER, WIDTH | Space between partials, balance of low and high, order in which cells enter, stereo |
| CEILING | Cells that are too high pile up at the top, as on the original, fall silent, or fold back |

At their starting places these leave the original as it was.

We had no instrument, manual or firmware: only published descriptions, photographs, and recordings of nine sounds before and after what is most likely an original. Cells that pile up at 13.7 kHz, and
sound that changes about thirty times a second, come from those recordings. Ranges, curves and shapes of its 32 waves are ours. [Its technical page](app/docs/ACXEL.md) says what is known, inferred and new.

## GENDYN

GENDYN follows dynamic stochastic synthesis, which Iannis Xenakis programmed in 1991. A wave is a few points joined by lines. Each time it goes round, every point takes a random step in height and in
length, between two barriers that throw it back. Narrow barriers and small steps give a tone that breathes, wide ones give noise. 224 recipes in fourteen families. It needs no file.

<img src="assets/screens/vault-gendyn.png" width="1024" height="768" alt="GENDYN: wave of one strand as it stands, each point between its two barriers, controls in two rows below" loading="lazy">

- **Pitch holds** while the wave goes on changing, because lengths are shares of the note's period. In 1991 pitch moved together with timbre. TEAR lets periods differ, up to noise.
- **A note has up to four strands,** A, B, C and D, each a wave of its own. They sound together or one after another: in SERIES, by CHANCE, by WALK or by MARKOV chain.
- **FIELDS** cuts each strand into stretches of sound and silence. LEAP moves a stretch by steps of the key, and KEEP TO holds lengths to note values.
- **F1 / F2** go through the strands, FIELDS, VOICE, BODY and MOTION. **Enter** on a strand's knob goes to the same knob of the next strand.

| On a strand | It is |
| --- | --- |
| POINTS | 2 to 24 |
| SHAPE | What points begin as: eight with a name, 24 by chance |
| LAW, STEP, WALLS | Heights: kind of chance, size of a step, distance between barriers |
| LAW, STEP, SPREAD | The same for lengths |
| JOIN | LINE, HOLD, ARC or SPIKE |
| SYMMETRY | WHOLE, HOLLOW or MIRROR |
| EVERY | Steps are taken every 1 to 64 periods |
| CLOCK | Points fall anywhere, or on every 1, 2, 4, 8 or 16 samples, which is rougher |

Filter, ring modulation, fold, envelope and motions are ours, and so are all recipes. [Its technical page](app/docs/GENDYN.md) says what is Xenakis's and what isn't.

## LUNA

Neutral Labs' Luna, of 2026: five square oscillators, logic gates, counter, two shift registers, multiplexer and three channels with low-pass gates, all joined by patch cables. Two effects follow.
One voice, and 109 recipes in nine families. It needs no file.

<img src="assets/screens/vault-luna.png" width="1024" height="768" alt="LUNA: sockets joined by coloured cables, lamps lit beside outputs, three channels on the right" loading="lazy">

- **Every socket takes a cable,** as on [ARP 2600](#patch-cables): **Enter** picks one up, arrows carry it to an output, Enter plugs it in, Back puts it down. Lamps show what is high now.
- **Hold a key and it plays by itself,** in time. Slow oscillators keep to note values, from 2 bars to 1/32. LOW OSC at FREE gives them back their own speed.
- **Keys work its three pads.** KEYS chooses between ALL three, SPLIT and TURN, one after another. AFTER says how long its clocks go on once the last key is up.
- **OSC 1 and 2 are tuned to a scale,** out of nine, some with 5, 7, 9, 15 or 17 notes to an octave.
- **Thirteen effects** in two slots: drive, delay, reverb, filters, comb, crush, chorus and phaser. Two sequences have up to 64 steps each.
- **X** on a socket draws another cable, hold X draws its section. A draw is kept only if something in it still sounds.

We had no instrument. Its thirteen effects give the same result as the original's in all 37 cases we ran. How far TILT goes, how low-pass gates close and how loud knobs are is inferred.

## STEAMPIPE

Erica Synths' Steampipe, of 2024: a physical model of a pipe. Steam, which is pressure or noise, is blown in, goes round in a loop as long as one period, is bent on the way and pushed back.
Eight voices, and 138 recipes in fifteen families, from flutes, organs and reeds to bells, drums and wind. It needs no file.

<img src="assets/screens/vault-steampipe.png" width="1024" height="768" alt="STEAMPIPE: pipe in the middle with what goes round in it, steam coming in from the left" loading="lazy">

- **PUSH** is how hard the pipe is driven back into itself, **RING** how long it goes on, **SOFT** how much each turn darkens. SPLIT cuts the pipe in two, OVERTONES moves partials off their places, END is OPEN or STOPPED.
- **The picture is the pipe as it sounds.** A second page has five slow oscillators, free or in note values, and what wheel, pressure and slide move.
- **Every draw is tuned before you hear it,** because nearly everything in a pipe moves its pitch. Turning a knob by hand retunes nothing.
- **VOICES** is POLY, MONO or UNISON, all eight on one key.
- It has no glide and no reverb of its own: VAULT's REVERB does that.

Against the original's voice, over 380 notes, the difference lies about 57 dB below the sound in the middling case. A few plucked recipes are up to two thirds of a semitone off on some keys, as a real pipe or string can be.

## MASK1

Kodamo's MASK1, of 2022. A sine is stored as 512 steps, and a counter walks through them. MASK, a number from 0 to 511, says which of the counter's nine bits get through. Where one is missing the counter
misses steps, repeats them or goes back, so one sine becomes hundreds of waves. Twelve voices, and 298 recipes in eleven families. It needs no file.

<img src="assets/screens/vault-mask1.png" width="1024" height="768" alt="MASK1: wave of oscillator 1 as it stands, nine bits of its mask under it, knobs below" loading="lazy">

- **Two such oscillators,** noise, two filters, four envelopes, two LFOs, one of four effects, and distortion at the end.
- **The picture is the wave as it sounds,** over the nine bits that make it.
- **WALK** lets a mask begin up to SETS OUT numbers away and go to its place: once, again and again, or there and back.
- **F1 / F2** go through OSC 1, OSC 2, FILTER, ENVS, LFOS, EFFECTS and HAND. **Enter** goes to the same knob of the other oscillator, envelope or LFO.
- **A new mask keeps the note.** Each has an octave of its own, and draws make up for it. Turn MASK by hand and the octave moves, as on the instrument.
- Its delay, reverb, arpeggiator and portamento aren't there.

Waves, envelopes, filters, LFOs and effects follow its own program, at its own rate. How its analogue output colours the sound isn't known.

## LIFEBLOOD, reverb and delay

**Y** opens [LIFEBLOOD](lifeblood.html) over the synthesizer, at VAULT's tempo. Back or F1 return to the panel. Play on its pages is
BYPASS.

The FX tab has REVERB and DELAY; SHIFT + F1 / F2 go from one to the other. Both start at 0% in every session.

- **REVERB:** LEVEL, MIX, DECAY, PREDELAY, WIDTH, LOW and HIGH. With LEVEL at 0% the others do nothing.
- **DELAY:** MIX, TIME (20 ms to 2 s), FEEDBACK and TONE. It is the master delay of GRANOLA and PARLIAMENT, crossed from side to side,
  and it comes before REVERB.

Either MIX goes from dry alone (0%) to wet alone (100%), with both whole at 50%. SPKR is the [SPEAKERS](manual.html#speakers) tab.

<img src="assets/screens/vault-fx.png" width="1024" height="768" alt="FX tab: REVERB left, DELAY right" loading="lazy">

## Snapshots and sessions

There are 64 **snapshots** and 64 **sessions**: hold Bank stores, tap recalls. Both hold the whole machine: every control, its
cables, sequence, octave, LIFEBLOOD, reverb, delay and whether it was playing. MIDI settings belong to the session, so a snapshot leaves your
sequencer's setup alone. [RECORDER](recorder.html) takes VAULT as source.

## VAULT in PARLIAMENT

[PARLIAMENT](parliament.html) seats four VAULTs, on MIDI channels 1 to 4. Tempo, key and LIFEBLOOD are PARLIAMENT's there. SHIFT + hold A
in its chamber draws a new sequence for the seat chosen. F1 / F2 change the tab in a seat's SETTINGS. SETUP begins there with SYNTH, which
changes the synthesizer sitting in that seat. Each is found again as you left it. Reverb and delay are PARLIAMENT's too.

## On Brick Pro

The right stick moves 5 to 20 controls at once. Click it to draw which ones, then turn it in a circle like a knob: each has its own
distance and direction. Back in the middle they are where they were.

- White frame marks each control it holds. It takes only controls that MODULATION leaves alone, and never a switch, VOLUME or PITCH.
- With TARGETS at ALL there is nothing left for it.
- **SHIFT + click** lets them go where they stand.
- Snapshots and sessions keep them.

The left stick is the [DJ filter](manual.html#dj-filter).
