# VAULT

VAULT holds classic synthesizers, recreated, each playable from a sequencer over MIDI. It is the thirteenth appliance, and
PARLIAMENT seats four of them. First on its shelf is Yamaha's CS-80. Since build 239.

A session holds one synthesizer. Enter VAULT and the shelf opens: LEFT / RIGHT a machine, ENTER takes it. It arrives with a
recipe and a sequence drawn, stopped, dry, with the key filter off.

## Hands

| | |
| --- | --- |
| LEFT / RIGHT | next control on panel |
| UP / DOWN | moves its cap, held it goes faster |
| ENTER | a switch's next place |
| SHIFT + UP / DOWN | OCTAVE, -3 to +3: everything it plays from the next note on, MIDI and sequence alike. Also in SETTINGS, SEQ |
| SHIFT + LEFT / RIGHT | next section |
| FUNC + UP / DOWN | row above or below |
| F1 / F2 | section back, section on |
| FUNC + F1 / F2 | undo, redo, thirty steps |
| PLAY | its sequence |
| Y | LIFEBLOOD over the synthesizer, its one stereo input. BACK or F1 returns. In a seat, PARLIAMENT's |
| SHIFT + Y | RECIPES by family. LEFT / RIGHT, or F1 / F2: family. UP / DOWN: recipe, with SHIFT five on. Each is heard as you reach it, through PLAY or over MIDI. ENTER takes it, BACK leaves the sound as it was, FUNC + X held takes it varied |
| SHIFT + B held | new sequence: pitch, rhythm and modulation at once |
| X | this control, drawn anew. Held: its section. SHIFT + X held: new tone. FUNC + X held: variation |
| A | MIDI LEARN for this control. FUNC + A lets go of its CC |
| B | SETTINGS: SETUP, SEQ, MIDI, CC, VERB, SPKR; F1 / F2 change the tab, in a seat too |
| Bottom middle | SNAPSHOTS, with SHIFT SESSIONS |
| Right stick (Brick Pro) | turned, 5 to 20 controls at once; its click draws them, SHIFT + click lets them go |

SHIFT + X held makes a tone of its own. It takes a recipe, crosses its rows, oscillators, filters, envelopes, ring and sub oscillator
with those of others, of its family and from elsewhere, then moves them. VOLUME is set by listening to it, so it is as loud as the
recipe it began from, and a tone that comes out silent is made again. It is named by family and number. Recipes themselves are in
SETUP, RECIPE.

REVERB's MIX goes from dry alone (0%) to wet alone (100%); at 50% both are whole. With REVERB at 0% it does nothing.

Draws start from recipes set by hand and never from chance alone. LEVEL, VOLUME, REVERB, the foot switches and MIDI are the
performer's: no draw moves them, save VOLUME, which comes with a recipe so that recipes are equally loud. Snapshots hold the
whole machine with its sequence, PLAY, SCALE, ROOT, OCTAVE, LEVEL, REVERB and LIFEBLOOD with its BYPASS. MIDI settings stay with the session, so a sequencer keeps its grip when
the sound is another.

LIFEBLOOD comes after LEVEL and before REVERB, and follows VAULT's TEMPO. Once opened, the synthesizer plays through it until VAULT is
left; PLAY on its pages is BYPASS. Its network and snapshots are saved beside the session, `slot-NN.lifeblood`.

## The right stick (Brick Pro)

As in ATTIC and UNIVERSE: turned in a circle like a knob, a turn and a half from the middle to either end.

- **Click** draws 5 to 20 controls, each with its own distance and direction, some up while others go down. In the middle they are
  where they were. **SHIFT + click** lets them go where they stand. Undo takes both back.
- It takes only controls MODULATION leaves alone, in any of its variations. When MODULATION is given one of them later, the stick
  lets go of it. With TARGETS at ALL nothing is left for it.
- Never a switch, VOLUME or PITCH, nor a control that does nothing just then (RING SPEED with RING at nothing).
- White frames mark what it holds. A control moved by hand or by a CC goes on from there. Snapshots and sessions keep it all.

## SEQ

Every synthesizer of VAULT has a sequence generator, alone and in a PARLIAMENT seat. SETTINGS, SEQ has three sides: PITCH, RHYTHM and
MODULATION. LEFT / RIGHT on the top line, or SHIFT + F1 / F2, goes from one to the next. Each has a die: ENTER on it, or X, rolls that
side and leaves the other two. SHIFT + B held rolls all three, from the panel or from SETTINGS. In PARLIAMENT's Seats view, SHIFT + A
held does it for the seat chosen. FUNC + F1 / F2 undo and redo. With SHIFT or FUNC, LEFT / RIGHT goes in larger steps.

**PITCH**

| | |
| --- | --- |
| SCOPE | ANY, LEAD, BASSLINE, CHORDS, ARPEGGIO, OSTINATO, PERCUSSION, DRONE, TWO HANDS, and PHRASE, the recipe's own. ANY picks one that suits the recipe |
| LINE | way of making notes, 63 in all: ten leads (SONG, CALL, ANSWER, ARCH, RUNS...), ten basses (ACID, WALKING, BERLIN...), ten kinds of chord, nine arpeggios, eight ostinati, six for drums, six drones, four for two hands |
| HARMONY, CHANGE | progression by degrees, and how long each chord stands. FREE: the seed's own progression, two to eight chords, each one that may follow the last. Draws take it about half the time. It runs on its own clock, so a short loop goes through a long progression |
| KEY | root note, C to B. SETUP's ROOT when its SCALE is on, else the sequence's own, drawn with the session. A seat takes PARLIAMENT's |
| SCALE | SETUP's when on, else the sequence's own, drawn with the session. A seat takes PARLIAMENT's |
| OCTAVE, RANGE | where it lies, how far it reaches |
| CYCLES | what a variation does. DRIFTS: a note or two change each time. ANSWERS: its end is another. MOVES: whole line up or down by degrees. OCTAVES: notes leap. TURNS: it starts elsewhere in itself. MIRRORS: its end upside down or backwards. FREE: any of these |
| VARIATION, EVERY | how much, and every how many cycles |

**RHYTHM**: TEMPO (PARLIAMENT's in a seat), RHYTHM (67: bars written out, from SINGING to KOPANITSA, and four made by rule, EUCLID,
SYNCOPATED, SIEVE, SCATTER), LENGTH 1 to 64 steps, CLOCK 1/2 to 1/32 with triplets, DENSITY (50% as written; under it weakest notes go
first, over it strongest empty places fill first), SWING, GATE (95% and over: held to the next note), ACCENT, and its own VARIATION and
EVERY.

**MODULATION** moves the panel's controls from lanes of events. TARGETS: none, one, or all of them. MOTION: STEPS, GLIDES, WAVES,
RAMPS, PULSES, BLOCKS or MIXED. DEPTH, PACE, SMOOTH, and its own VARIATION and EVERY. It moves around the values on the panel and never
writes them: STOP, and the panel is heard as it stands. A control moved by hand or by a CC takes its modulation along. VOLUME,
PITCH, the foot switches, LEVEL and REVERB stay the performer's. Switches turn on the half bar at the soonest. Feet go by octaves, so
nothing leaves the key.

Names are frames, never pieces. A RHYTHM says how dense a bar is, where it leans and how close its notes come; each seed strikes its
own bar in that manner. A timeline (SON CLAVE, SHIKO...) keeps its long and short steps and puts them in another order. A LINE says
how it moves; its cells, loops, voicings and turns are the seed's. Out of 60 seeds of one rhythm, 84% give a bar no other gave; of one
line, 95%. Scale, harmony, phrase form and cadence hold throughout.

How it works (`src/vault_seq.cpp`, our own code): nothing is stored but seeds and settings. Any cycle is worked out from them and its
number, the same each time, so a snapshot brings back every variation to come and the screen shows the very cycle that is heard. A line
is made at home first, motif before notes, with phrase form and cadence. A cycle's variation is laid over it, then harmony bends it:
strong notes of a lead go to the nearest chord tone, a bass follows the root, chords take the nearest inversion. After eight
variations home returns. A cycle never holds more than eight notes. With many TARGETS they share up to six motions and each goes
less far, so all of them at once is still one sound.

`vault_render seq SEED [cycles] [scope]` prints one, `tune SEED SECONDS FILE [scope] [recipe]` renders it, `survey N` measures N of each scope.

## MIDI

Notes come in over Bluetooth MIDI, or over USB with USB AUDIO IN on (SETTINGS, MIDI, USB, or the device's USB tab), which makes the
Brick the host. OXI One has been played over Bluetooth. SEQ12 has DIN sockets alone: it needs a USB MIDI interface or a Bluetooth MIDI adapter. OXI One connects either way.

- **CHANNEL** ALL, or 1 to 16. With ALL, each channel's bend and pressure reach that channel's notes alone, so OXI One MkII's
  Channel Multiplex plays them one by one.
- **SCALE and ROOT** (SETUP) hold incoming notes to a key, nearest note first. OFF by default: OXI One does this itself, SEQ12 does
  not. In PARLIAMENT, SCALE ON takes PARLIAMENT's key.
- **PRESSURE** of a channel goes to ALL NOTES, to the LAST NOTE, or nowhere (EACH NOTE ONLY). Polyphonic pressure always reaches its note.
- **TOUCH CC** makes a control change the touch, for sequencers without aftertouch.
- **PROGRAM** change recalls SNAPSHOTS 1 to 64, or recipes, or nothing. It reaches the first 128 recipes; RECIPES reaches all.
- **MPE** on: channel 1 master, 2 to 16 a note each, CC 74 slides its filters.
- **PICKUP** on: a knob takes hold once it passes where the control stands.
- **KEEP** stores this MIDI setup for new sessions.

Every control has a CC from the start, can learn another, and has an NRPN with fourteen bits: MSB 16, LSB from the chart. Numbers with a
meaning of their own are not given away: 1 wheel (vibrato), 6 and 38 data, 7 volume, 11 expression, 64 sustain, 65 portamento, 66
sostenuto, 96 to 101. OXI One sends 105 to 107 as transport, so nothing sits there. Notes land where they fell inside the
audio block, one block later, so sixteenths keep their spacing.

`reference/VAULT-CS-80.oxiindef` names every lane on OXI One. `vault_render cc FILE` writes it.

## CS-80

The panel is all that stands above its keys, black, wider than the screen. Performance levers rest at the top and are
pulled down for more, as on the instrument. Ninety-three controls in eighteen sections, twenty-two factory tones, 309 recipes in eighteen
families. Our own code throughout.

### What it is made of

Eight notes, two channels each. A channel is a sawtooth, a pulse with its own width modulation, noise, a high-pass then a low-pass filter
of twelve decibels, a sine that joins after both filters, and two amplifiers. After the sum of all: ring modulator, then
tremolo or chorus. Eight notes held cost 0.3% of one Mac core; on the Brick it is not measured yet.

### What is documented, and where

| | Law here | Source |
| --- | --- | --- |
| Filter cutoff | 1 kHz at 5 V for C an octave under middle C; follows the key; 22.6 Hz at the least | service manual, filter chip |
| Resonance | Q 0.5 to 5, never oscillates; lever and RESONANCE meet halfway; softer at high cutoffs | service manual; Haible's model |
| What moves the filters | low-pass, in lever volts: IL and AL 4.15, BRILLIANCE 2.66, touch 6.4, keyboard 2.76. High-pass: 0.47 of the envelope, 0.325 of the rest | resistors, service manual pages 39, 41 |
| Filter envelope | starts under the lever by IL, up by AL, settles on the lever, let go falls to IL again | owner's manual |
| Times | attack 1 ms to 1 s, decay and release 10 ms to 10 s, double for each volt | service manual |
| Level | LEVEL, both touches, keyboard and sub oscillator add as currents: touch opens a voice from nothing | page 41 |
| Initial touch | held with the note, sags over 3.3 s | keyboard circuit |
| BEND | starts five semitones' worth under, gone in 50 ms | page 17; its depth is inferred |
| Ring modulator | one for all; sine; its envelope raises SPEED by about 5.5 octaves, starts again only once all keys are up; MODULATION fades from sound to product | service manual |
| Tremolo, chorus | one delay line with two taps, four amplifiers moved by a quick and a slow sine, nine to one | overall diagram, page 56 |
| Portamento | 0.17 ms to 0.16 s a semitone | service manual |
| Levels | sine 1.00 V, square through open filters 0.80 V | adjustment procedure |
| Notes | eight, next free circuit in turn, a ninth key is silent | owner's manual |
| SUSTAIN I, II | I: ringing notes stay where they are when the ribbon moves. II: a new note ends them | owner's manual |
| Tones | levers of all twenty-two read off the manual's diagrams, to a third of a mark | owner's manual, pages 28 to 30 |

### What is inferred

No page read gives these: depth of vibrato and bend in cents (set so that DETUNE is one semitone, the others in the ratio of their
resistors: 1.07, 1.31, 5), octaves a volt at the filter (0.87), overshoot of the envelopes' attack, where the filters begin to bend, how
far the chorus moves its clock, full swing of the sub oscillator. Each is one constant at the top of `src/vault_cs80_dsp.cpp` or in
`src/vault_cs80.hpp`: a recording or a plug-in beside it settles them.

Every one of the sixteen circuits has its own fixed error in pitch, cutoff, time and level, and drifts a little.

Sources: [owner's and service manuals](https://synthfool.com/docs/Yamaha/CS_Series/), [adjustment
procedure](https://archive.org/details/sm_CS80_Adjustment_Procedures_and_updates), [overall
schematic](https://archive.org/details/cs80_circ4), Jürgen Haible's filter model. Teaching patches of the owner's manual are among the
recipes, marked M in `src/vault_cs80_recipes.inc`. For the later ones, pairings of factory tones documented on records, Yamaha's patch
charts for CS-10 and CS-30 and descriptions of published banks were starting points; their settings are our own.

### Chart

| Section | Control | CC | NRPN | Places |
| --- | --- | --- | --- | --- |
| SUSTAIN, PORTAMENTO | FOOT PEDAL | 26 | 16, 0 | 2 |
| SUSTAIN, PORTAMENTO | SUSTAIN | 27 | 16, 1 | |
| SUSTAIN, PORTAMENTO | PORTAMENTO | 5 | 16, 2 | |
| SUSTAIN, PORTAMENTO | SUSTAIN FOOT SWITCH | 28 | 16, 3 | 2 |
| SUSTAIN, PORTAMENTO | PORTAMENTO FOOT SWITCH | 37 | 16, 4 | 2 |
| SUSTAIN, PORTAMENTO | SUSTAIN MODE | 30 | 16, 5 | 2 |
| SUSTAIN, PORTAMENTO | PORTAMENTO, GLISSANDO | 29 | 16, 6 | 2 |
| TREMOLO, CHORUS | TREMOLO, CHORUS SPEED | 31 | 16, 7 | |
| TREMOLO, CHORUS | TREMOLO, CHORUS DEPTH | 33 | 16, 8 | |
| TREMOLO, CHORUS | TREMOLO | 34 | 16, 9 | 2 |
| TREMOLO, CHORUS | CHORUS | 35 | 16, 10 | 2 |
| TREMOLO, CHORUS | TREMOLO, CHORUS | 36 | 16, 11 | 2 |
| VCO I | I PWM SPEED | 40 | 16, 12 | |
| VCO I | I PWM | 41 | 16, 13 | |
| VCO I | I PULSE WIDTH | 42 | 16, 14 | |
| VCO I | I SQUARE | 43 | 16, 15 | 2 |
| VCO I | I SAWTOOTH | 44 | 16, 16 | 2 |
| VCO I | I NOISE | 45 | 16, 17 | |
| VCF I | I HPF | 46 | 16, 18 | |
| VCF I | I HPF RESONANCE | 47 | 16, 19 | |
| VCF I | I LPF | 48 | 16, 20 | |
| VCF I | I LPF RESONANCE | 49 | 16, 21 | |
| VCF I | I FILTER INITIAL LEVEL | 50 | 16, 22 | |
| VCF I | I FILTER ATTACK LEVEL | 51 | 16, 23 | |
| VCF I | I FILTER ATTACK | 52 | 16, 24 | |
| VCF I | I FILTER DECAY | 53 | 16, 25 | |
| VCF I | I FILTER RELEASE | 54 | 16, 26 | |
| VCA I | I VCF LEVEL | 55 | 16, 27 | |
| VCA I | I SINE | 56 | 16, 28 | |
| VCA I | I ATTACK | 57 | 16, 29 | |
| VCA I | I DECAY | 58 | 16, 30 | |
| VCA I | I SUSTAIN | 59 | 16, 31 | |
| VCA I | I RELEASE | 60 | 16, 32 | |
| VCA I | I LEVEL | 61 | 16, 33 | |
| TOUCH I | I INITIAL BRILLIANCE | 62 | 16, 34 | |
| TOUCH I | I INITIAL LEVEL | 63 | 16, 35 | |
| TOUCH I | I AFTER BRILLIANCE | 12 | 16, 36 | |
| TOUCH I | I AFTER LEVEL | 13 | 16, 37 | |
| VCO II | II PWM SPEED | 14 | 16, 38 | |
| VCO II | II PWM | 68 | 16, 39 | |
| VCO II | II PULSE WIDTH | 69 | 16, 40 | |
| VCO II | II SQUARE | 70 | 16, 41 | 2 |
| VCO II | II SAWTOOTH | 71 | 16, 42 | 2 |
| VCO II | II NOISE | 72 | 16, 43 | |
| VCF II | II HPF | 73 | 16, 44 | |
| VCF II | II HPF RESONANCE | 119 | 16, 45 | |
| VCF II | II LPF | 75 | 16, 46 | |
| VCF II | II LPF RESONANCE | 76 | 16, 47 | |
| VCF II | II FILTER INITIAL LEVEL | 77 | 16, 48 | |
| VCF II | II FILTER ATTACK LEVEL | 78 | 16, 49 | |
| VCF II | II FILTER ATTACK | 79 | 16, 50 | |
| VCF II | II FILTER DECAY | 80 | 16, 51 | |
| VCF II | II FILTER RELEASE | 81 | 16, 52 | |
| VCA II | II VCF LEVEL | 82 | 16, 53 | |
| VCA II | II SINE | 83 | 16, 54 | |
| VCA II | II ATTACK | 84 | 16, 55 | |
| VCA II | II DECAY | 85 | 16, 56 | |
| VCA II | II SUSTAIN | 86 | 16, 57 | |
| VCA II | II RELEASE | 87 | 16, 58 | |
| VCA II | II LEVEL | 88 | 16, 59 | |
| TOUCH II | II INITIAL BRILLIANCE | 89 | 16, 60 | |
| TOUCH II | II INITIAL LEVEL | 90 | 16, 61 | |
| TOUCH II | II AFTER BRILLIANCE | 91 | 16, 62 | |
| TOUCH II | II AFTER LEVEL | 92 | 16, 63 | |
| PITCH | PITCH | 93 | 16, 64 | |
| PITCH | FINE PITCH | 94 | 16, 65 | |
| PITCH | DETUNE CH II | 95 | 16, 66 | |
| RING MODULATOR | RING ATTACK TIME | 18 | 16, 67 | |
| RING MODULATOR | RING DECAY TIME | 19 | 16, 68 | |
| RING MODULATOR | RING DEPTH | 20 | 16, 69 | |
| RING MODULATOR | RING SPEED | 21 | 16, 70 | |
| RING MODULATOR | RING MODULATION | 22 | 16, 71 | |
| SUB OSCILLATOR | SUB OSCILLATOR | 104 | 16, 72 | 6 |
| SUB OSCILLATOR | SUB OSCILLATOR SPEED | 15 | 16, 73 | |
| SUB OSCILLATOR | SUB OSCILLATOR TO VCO | 16 | 16, 74 | |
| SUB OSCILLATOR | SUB OSCILLATOR TO VCF | 17 | 16, 75 | |
| SUB OSCILLATOR | SUB OSCILLATOR TO VCA | 108 | 16, 76 | |
| FEET | I FEET | 102 | 16, 77 | 6 |
| FEET | II FEET | 103 | 16, 78 | 6 |
| TONE SELECTOR | I TONE | 23 | 16, 79 | 12 |
| TONE SELECTOR | II TONE | 24 | 16, 80 | 12 |
| MIX | MIX | 8 | 16, 81 | |
| MIX | BRILLIANCE | 109 | 16, 82 | |
| MIX | RESONANCE | 110 | 16, 83 | |
| TOUCH RESPONSE | INITIAL PITCHBEND | 111 | 16, 84 | |
| TOUCH RESPONSE | AFTER TO SUB SPEED | 112 | 16, 85 | |
| TOUCH RESPONSE | AFTER TO SUB VCO | 113 | 16, 86 | |
| TOUCH RESPONSE | AFTER TO SUB VCF | 114 | 16, 87 | |
| KEYBOARD CONTROL | BRILLIANCE LOW | 115 | 16, 88 | |
| KEYBOARD CONTROL | BRILLIANCE HIGH | 116 | 16, 89 | |
| KEYBOARD CONTROL | LEVEL LOW | 117 | 16, 90 | |
| KEYBOARD CONTROL | LEVEL HIGH | 118 | 16, 91 | |
| KEYBOARD CONTROL | VOLUME | 25 | 16, 92 | |

## For the next machine

A machine is a table of controls, its recipes, a panel and an engine (`VaultMachine` in `src/vault.hpp`, `VaultEngine` in
`src/vault_dsp.hpp`). Draws, MIDI, LEARN, key filter, snapshots, sessions, undo and PARLIAMENT's seats come with the shelf. Sessions
name controls by their ids: ids never change, recipes are only ever added.

`vault_render` (Mac) measures every recipe (`check`), renders one (`wav`), plays a sound by its levers (`patch`), draws the pages
(`screens`). After a change of sound or recipes, run `tools/vault_loudness.py` with its path.
