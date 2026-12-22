# VAULT

VAULT holds classic synthesizers, recreated. Each session is one of them, played over MIDI from a hardware sequencer or
keyboard, or by VAULT's own sequence generator. There are four on its shelf: Yamaha's [CS-80](#cs-80), of 1977; ARP's
[2600](#arp-2600), of 1971, with its patch cables; [BIOFIELD](#biofield), modeled after the Blofeld; and New England Digital's
[Synclavier](#synclavier), of 1980.

CS-80 and ARP 2600 follow figures in makers' manuals and schematics. SYNCLAVIER follows source code New England Digital's heirs
published. Part of BIOFIELD's DSP is translated from the original. Each panel is laid out as on the instrument, on black.

<img src="assets/screens/vault-panel.png" width="1024" height="768" alt="CS-80's panel: levers of VCO, VCF and VCA in two rows, sub oscillator, feet and tone selector below" loading="lazy">

## First sound

1. Open VAULT, on the home screen's third page. The shelf shows its synthesizers: left / right choose, **Enter** takes one.
2. Press **Play**. It arrives with a recipe and a sequence already drawn.
3. Hold **SHIFT + X** for a new tone, or **SHIFT + B** for a new sequence.
4. Press **SHIFT + Y** to go through recipes by family.
5. **FUNC + F1** takes back the last thing done, up to thirty steps.

To play it from a sequencer, see [MIDI](#midi).

<img src="assets/screens/vault-shelf.png" width="1024" height="768" alt="VAULT's shelf: BIOFIELD, 16 voices, third of four" loading="lazy">

## Panel

The panel is wider than the screen and scrolls with the control chosen. Top line shows the recipe, the control and its value.
Performance levers rest at the top and are pulled down for more, as on the instrument.

| To | Do this |
| --- | --- |
| Next control | Left / right |
| Move it (faster when held) | Up / down |
| Next place of a switch | Enter |
| Take a cable in hand, on a jack of ARP 2600 | Enter (see [patch cables](#patch-cables)) |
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
of its own in seventeen, BIOFIELD 484 in eighteen, SYNCLAVIER 252 in fourteen. SHIFT + Y opens them:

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
| CYCLES | What changes as it goes round: a note or two DRIFTS, its end ANSWERS, the line MOVES by degrees, leaps OCTAVES, TURNS or MIRRORS. FREE is any of these |
| VARIATION, EVERY | How much changes, and every how many cycles |

After eight variations it comes back to where it started.

<img src="assets/screens/vault-pitch.png" width="1024" height="768" alt="SEQ tab, PITCH side: die, notes of the cycle heard, and eleven settings with KEY and SCALE" loading="lazy">

**RHYTHM** has TEMPO, RHYTHM (67 of them), LENGTH (1 to 64 steps), CLOCK (1/2 to 1/32, with triplets), DENSITY, SWING, GATE, ACCENT,
and its own VARIATION and EVERY. A rhythm's name says how dense a bar is and where it leans. The bar itself is drawn,
so the same name gives different bars. At 50% DENSITY the bar is as drawn; below it the weakest notes go first.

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
[CS-80](app/docs/VAULT.md#chart), [ARP 2600](app/docs/VAULT.md#chart-1), [BIOFIELD](app/docs/VAULT.md#chart-2) and
[SYNCLAVIER](app/docs/VAULT.md#chart-3) have all of them, and there are instrument definitions for
OXI One: [CS-80](app/docs/reference/VAULT-CS-80.oxiindef), [ARP 2600](app/docs/reference/VAULT-ARP-2600.oxiindef),
[BIOFIELD](app/docs/reference/VAULT-BIOFIELD.oxiindef), [SYNCLAVIER](app/docs/reference/VAULT-SYNCLAVIER.oxiindef).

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

Sixteen voices, modeled after the Blofeld. Each has three oscillators with wavetables, two filters, four envelopes and three LFOs, joined by a matrix of
sixteen modulations. Two effects follow. Part of its DSP is translated from the original.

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
- 237 controls, 32 voices, and 252 recipes in fourteen families, all made for it: bells, glass, gongs, plates, frozen things, pads, keys,
  basses, leads and drones.

Pitches, tables, envelopes and steps come from New England Digital's source, published in 2017. We haven't compared it with a real
instrument. Early versions kept the coarse 8-bit steps of its voice card and hissed around every note, so waves, FM and envelopes are smooth
here. [VAULT's technical page](app/docs/VAULT.md#synclavier) says what is documented, inferred and guessed.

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
