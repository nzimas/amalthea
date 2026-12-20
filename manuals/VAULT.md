# VAULT

VAULT holds classic synthesizers, recreated. Each session is one of them, played over MIDI from a hardware sequencer or
keyboard, or by VAULT's own sequence generator. Yamaha's CS-80, of 1977, is the first on its shelf.

The engine is our own code. Its filters, envelopes, touch and levels follow figures in Yamaha's service manual, and its panel is all
that stands above the CS-80's keys.

<img src="assets/screens/vault-panel.png" width="1024" height="768" alt="CS-80's panel: levers of VCO, VCF and VCA in two rows, sub oscillator, feet and tone selector below" loading="lazy">

## First sound

1. Open VAULT, on the home screen's third page. The shelf shows its synthesizers: left / right choose, **Enter** takes one.
2. Press **Play**. It arrives with a recipe and a sequence already drawn.
3. Hold **SHIFT + X** for a new tone, or **SHIFT + B** for a new sequence.
4. Press **SHIFT + Y** to go through recipes by family.
5. **FUNC + F1** takes back the last thing done, up to thirty steps.

To play it from a sequencer, see [MIDI](#midi).

<img src="assets/screens/vault-shelf.png" width="1024" height="768" alt="VAULT's shelf: CS-80, Yamaha 1977, 8 voices" loading="lazy">

## Panel

The panel is wider than the screen and scrolls with the control chosen. Top line shows the recipe, the control and its value.
Performance levers rest at the top and are pulled down for more, as on the instrument.

| To | Do this |
| --- | --- |
| Next control | Left / right |
| Move it (faster when held) | Up / down |
| Next place of a switch | Enter |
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

LEVEL, REVERB, foot switches and MIDI settings are yours: no draw moves them.

## Recipes

There are 309 recipes in eighteen families, from brass, strings, keys and basses to drum sounds, drones and effects. SHIFT + Y opens
them:

- Left / right, or F1 / F2, change the family. Up / down choose the recipe, five at a time with SHIFT.
- Each is heard as you reach it, with **Play** on or over MIDI.
- **Enter** takes it. **Back** leaves the sound as it was. FUNC + hold X takes it varied.

<img src="assets/screens/vault-recipes.png" width="1024" height="768" alt="RECIPES: families on the left with how many each has, recipes of ORGANS on the right" loading="lazy">

The twenty-two factory tones are on the panel, on TONE SELECTOR.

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

**MODULATION** moves controls of the panel. TARGETS says how many, from none to all of them. MOTION is how they move (STEPS, GLIDES,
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

Each of the 93 controls has a CC from the start and an NRPN of fourteen bits. The CC tab lists them from A to Z, and SHIFT + up / down go to
the next letter. The [chart](app/docs/VAULT.md#chart) has all of them, and there is an
[instrument definition for OXI One](app/docs/reference/VAULT-CS-80.oxiindef).

While MIDI comes in, the Brick does not power off by itself.

## CS-80

Eight notes, two channels each. A channel has sawtooth, pulse with its own width modulation, and noise, then high-pass and low-pass
filters, a sine added after them, and an amplifier. After all of them come ring modulator and tremolo or chorus.

As on the instrument, a ninth key is silent until one is let go. Touch opens both filter and level, by how hard a key is struck
and by pressure after it, so a sequencer that sends velocity and pressure gets more out of it.

We worked from the owner's and service manuals, adjustment procedure and schematics, not from an instrument. Some values aren't
in those documents, such as depth of vibrato and how the filters distort, and we set them by inference.
[VAULT's technical page](app/docs/VAULT.md#cs-80) lists which are documented and which are not.

## LIFEBLOOD and reverb

**Y** opens [LIFEBLOOD](lifeblood.html) over the synthesizer, at VAULT's tempo. Back or F1 return to the panel. Play on its pages is
BYPASS.

REVERB starts at 0% in every session. Its VERB tab has MIX, from dry alone (0%) to wet alone (100%), with both whole at 50%, then DECAY,
PREDELAY, WIDTH, LOW and HIGH. SPKR is the [SPEAKERS](manual.html#speakers) tab.

## Snapshots and sessions

There are 64 **snapshots** and 64 **sessions**: hold Bank stores, tap recalls. Both hold the whole machine: every control, its
sequence, octave, LIFEBLOOD, reverb and whether it was playing. MIDI settings belong to the session, so a snapshot leaves your
sequencer's setup alone. [RECORDER](recorder.html) takes VAULT as source.

## VAULT in PARLIAMENT

[PARLIAMENT](parliament.html) seats four VAULTs, on MIDI channels 1 to 4. Tempo, key and LIFEBLOOD are PARLIAMENT's there. SHIFT + hold A
in its chamber draws a new sequence for the seat chosen. F1 / F2 change the tab in a seat's SETTINGS.

## On Brick Pro

The right stick moves 5 to 20 controls at once. Click it to draw which ones, then turn it in a circle like a knob: each has its own
distance and direction. Back in the middle they are where they were.

- White frame marks each control it holds. It takes only controls that MODULATION leaves alone, and never a switch, VOLUME or PITCH.
- With TARGETS at ALL there is nothing left for it.
- **SHIFT + click** lets them go where they stand.
- Snapshots and sessions keep them.

The left stick is the [DJ filter](manual.html#dj-filter).
